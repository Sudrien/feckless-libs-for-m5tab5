/*
 * lcd.c -- the Tab5's panel and backlight. See lcd.h.
 *
 * Carved out of defeatist-music-player-for-m5tab5's player.c, where it
 * was never a module of its own; the import commit records which lines.
 * The comments are as they were there, and "this file" in them means
 * player.c.
 *
 * SPDX-License-Identifier: MIT
 */

#include "lcd.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_check.h"
#include "esp_idf_version.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "driver/i2c_master.h"
#include "esp_lcd_ili9881c.h"
#include "esp_lcd_st7121.h"
#include "esp_lcd_st7123.h"
#include "esp_ldo_regulator.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hal/axi_icm_ll.h"

/* esp-bsp's m5stack_tab5 init tables, Apache-2.0 (their headers say so):
 * priv_include/disp_init_data.h and disp_init_data_1.h, unchanged. */
#include "ili9881c_init.h"
#include "st7123_init.h"

static const char *TAG = "tab5_lcd";

/*
 * ---- Display: three panels, portrait native ----
 *
 * The Tab5 has shipped with three, and nothing on the DSI side tells
 * them apart (lcd_controller_t). Which one is fitted is read from the
 * touch controller on the internal I2C bus, as esp-bsp's m5stack_tab5
 * and M5GFX do: detect() below.
 *
 * The ST7121 settings are this file's own, from the player, and every
 * comment below about clocks and porches is about it. The ILI9881C and
 * ST7123 take esp-bsp's m5stack_tab5 timing, lane rate and init table
 * (src/bsp_display.c, 1.3.4), but for one thing: the ST7123's 70 MHz is
 * asked for as the 80 MHz the divider makes of it, with the porch
 * stretched to keep its refresh, as the ST7121's is (see "What the clock
 * really is"). IDF does the same itself, with a warning.
 */
/* LCD_H_RES, LCD_V_RES: lcd.h */
#define LCD_BITS_PER_PIXEL      (16)
#define DSI_DATA_LANES          (2)
/*
 * Sized to the pixel clock with a margin, not set as high as the PHY
 * will go. See the note below on why that is not the same thing.
 *
 *   720 x 1280 RGB565 at DPI_CLOCK_MHZ = 70 MHz
 *   -> 70 MHz x 16 bits / 2 lanes = 560 Mbps per lane required
 *   -> 700 is 25% over, against Espressif's recommended ~20%
 *
 * Documented floor is 480 and the ceiling on this part is 1500.
 */
#define DSI_LANE_RATE_MBPS      (770)
/*
 * Back to 70 MHz, which is ~57.3 Hz. 29 MHz blanked the panel.
 *
 * The reasoning that got it to 29 still stands as far as it goes. The
 * DPI peripheral reads the framebuffer out of PSRAM continuously and
 * cannot wait; miss a line and the DSI bridge underruns, the panel goes
 * cyan for a frame, and the ISR in esp_lcd/dsi/esp_lcd_panel_dpi.c
 * prints
 *
 *   can't fetch data from external memory fast enough, underrun happens
 *
 * Nothing here can yield to that fetch -- it is a DMA master on the AXI
 * bus rather than a task -- so the only lever is how much it asks for,
 * and at 1.84 MB a frame the refresh rate IS the bandwidth:
 *
 *   total = (720+2+40+40) x (1280+20+24+200) = 802 x 1524 = 1,222,248
 *   70 MHz -> 57.3 Hz -> 105 MB/s
 *   50 MHz -> 40.9 Hz ->  75 MB/s
 *   29 MHz -> 23.7 Hz ->  44 MB/s
 *
 * What that reasoning left out is that the rate is not ours to choose
 * freely. The ST7121 runs its own timing generator locked to the
 * incoming VSYNC, and below its lock range it stops driving the glass
 * rather than degrading: backlight on, esp_lcd_panel_init() returning
 * ESP_OK, the log clean to the last line, and a black screen. There is
 * no error anywhere, because from the SoC's side nothing failed.
 *
 * 24 Hz is under that floor. Where the floor actually is has not been
 * measured -- 70 is the only rate this panel is known to hold, which is
 * why it is what this reverts to rather than something in between.
 *
 * To find it, walk down one step at a time and reflash at each:
 *
 *   60 -> 49.1 Hz -> 90 MB/s
 *   55 -> 45.0 Hz -> 83 MB/s
 *   50 -> 40.9 Hz -> 75 MB/s
 *   45 -> 36.8 Hz -> 68 MB/s
 *
 * and take one step back from wherever it goes dark. Two things to know
 * while doing it:
 *
 *   - The number here is not the number on the wire.
 *     dpi_panel_create() divides the source clock by an INTEGER, via
 *     mipi_dsi_hal_host_dpi_calculate_divider(), so the rate is the
 *     nearest the divider allows and not what is written above. Log the
 *     divider before trusting any of the figures in this comment.
 *   - DSI_LANE_RATE_MBPS is sized to this, and the reasoning that used
 *     to be here -- that the lane rate is the wire, not the memory, so a
 *     bigger margin costs nothing -- is wrong in the way that matters.
 *     Average bandwidth, yes. Burstiness, no: the bridge drains its line
 *     buffer at wire speed and then waits, so the faster the wire the
 *     more the fetch looks like a spike rather than a stream, and a
 *     spike is what a fetch that cannot wait underruns on. Espressif's
 *     LCD FAQ lists a lane rate mismatched to the pixel clock as a cause
 *     of this exact blue-screen symptom and recommends sizing it about
 *     20% above what the clock demands. 965 against a demand of 560 was
 *     72% above.
 *
 *     So the two move together. If the pixel clock comes down, work the
 *     lane rate out again: pixel clock x 16 bits / 2 lanes, plus a
 *     fifth, against a documented floor of 480. If a low rate ever gives
 *     a sheared or misaligned picture rather than a black one, that is
 *     the mismatch to go and look at.
 *
 * And the honest conclusion from the attempt: this is the smaller and
 * riskier of the two levers. The clock buys tens of MB/s and can blank
 * the panel. ui_draw() spends around 160 MB/s repainting the transport
 * bar at 50 Hz under a finger -- a full 560-row clear, a 720-column
 * envelope loop, a 560-row blit, a bubble memcpy and a second blit --
 * and shrinking that carries no risk of anything going dark. Do that
 * first.
 */
/*
 * What the clock really is. The DPI clock is PLL_F240M divided by an
 * integer, rounded (mipi_dsi_hal_host_dpi_calculate_divider, the same
 * in IDF 6.1): 240 / 70 = 3.43 -> 3 -> 80 MHz. So the "70" this used to
 * ask for has always run at 80. IDF 6.1 warns
 *
 *   DPI clock adjusted from 70.00 MHz to 80.00 MHz, compensated hfp=155
 *
 * and stretches the front porch to keep 57.3 Hz. Asked for as a clock
 * the divider can make, with the porch set here, there is nothing to
 * adjust.
 *
 * 80 MHz, hfp 155, lane 770 Mbps:
 *   refresh = 80 MHz / ((720 + 2 + 40 + 155) x 1524)
 *   lane need = 80 x 16 / 2 = 640 Mbps; 770 is 20% over that
 */
#define DPI_HFP                 (155)
#define DPI_CLOCK_MHZ           (80)

#define DSI_PHY_LDO_CHAN        (3)
#define DSI_PHY_LDO_VOLTAGE_MV  (2500)

#define LCD_BACKLIGHT_GPIO      (GPIO_NUM_22)
#define LCD_LEDC_CHANNEL        (LEDC_CHANNEL_1)
#define LCD_LEDC_TIMER          (LEDC_TIMER_0)
#define LCD_LEDC_DUTY_RES       (LEDC_TIMER_12_BIT)
/* LCD_LEDC_DUTY_MAX: lcd.h */
#define LCD_LEDC_FREQ_HZ        (5000)

#define DPI_COLOR_FORMAT        (LCD_COLOR_FMT_RGB565)

static esp_lcd_panel_handle_t s_panel;
static lcd_controller_t       s_ctrl = LCD_CTRL_UNKNOWN;

/* What each panel is driven at. */
typedef struct {
    const char *name;
    uint32_t lane_mbps;
    uint32_t dpi_mhz;
    uint16_t hpw, hbp, hfp, vpw, vbp, vfp;
} panel_timing_t;

static const panel_timing_t TIMING[] = {
    [LCD_CTRL_ST7121]  = { "ST7121",  DSI_LANE_RATE_MBPS, DPI_CLOCK_MHZ,
                           2, 40, DPI_HFP, 20, 24, 200 },
    /* esp-bsp: BSP_LCD_MIPI_DSI_LANE_BITRATE_MBPS 1000; 60 MHz, which
     * 240 MHz divides exactly. */
    [LCD_CTRL_ILI9881C] = { "ILI9881C", 1000, 60, 40, 140, 40, 4, 20, 20 },
    /* esp-bsp: 1000 Mbps; 70 MHz, hfp 40 -> 80 MHz and
     *   (720+2+40+40) x (1280+2+8+220) = 802 x 1510 at 70 MHz = 57.8 Hz
     *   80 MHz / (57.8 Hz x 1510) = 917 -> hfp 917 - 762 = 155
     * the ST7121's hfp too. 640 Mbps needed at 80 MHz; 1000 is over. */
    [LCD_CTRL_ST7123]  = { "ST7123",  1000, 80, 2, 40, 155, 2, 8, 220 },
};

/*
 * Which panel, from the touch controller beside it:
 *
 *   0x55 answers, firmware version (register 0x0000) 1  ST7121
 *   0x55 answers, firmware version 3                    ST7123
 *   GT911 at 0x14 (its backup address) answers          ILI9881C
 *
 * esp-bsp's bsp_get_board_version() and M5GFX's rule. The touch engine
 * takes a while out of reset (esp-bsp waits 500 ms before asking), so
 * this asks for up to TOUCH_WAIT_MS rather than once. An ST part that
 * answers with another version is taken for an ST7123, as espp's BSP
 * does: the more common one.
 *
 * The bus is the application's -- tab5io's, I2C port 0 -- found by
 * port so lcd_init() keeps its signature (and the box ABI its call).
 * With no bus, or nothing answering, the ST7121, as before.
 */
#define LCD_I2C_PORT        (0)
#define ST_TOUCH_ADDR       (0x55)
#define GT911_ADDR          (0x14)
#define TOUCH_WAIT_MS       (1000)

static lcd_controller_t detect(void)
{
    i2c_master_bus_handle_t bus = NULL;
    if (i2c_master_get_bus_handle(LCD_I2C_PORT, &bus) != ESP_OK || !bus) {
        ESP_LOGW(TAG, "no I2C bus %d: taking the panel for an ST7121", LCD_I2C_PORT);
        return LCD_CTRL_ST7121;
    }
    i2c_master_dev_handle_t dev = NULL;
    const i2c_device_config_t dc = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = ST_TOUCH_ADDR,
        .scl_speed_hz = 100000,
    };
    bool st_seen = false;
    int last = -1;
    lcd_controller_t found = LCD_CTRL_UNKNOWN;
    for (int t = 0; t < TOUCH_WAIT_MS / 20 && found == LCD_CTRL_UNKNOWN; t++) {
        if (i2c_master_probe(bus, ST_TOUCH_ADDR, 20) == ESP_OK) {
            st_seen = true;
            if (!dev && i2c_master_bus_add_device(bus, &dc, &dev) != ESP_OK) dev = NULL;
            const uint8_t reg[2] = { 0x00, 0x00 };
            uint8_t ver = 0;
            if (dev && i2c_master_transmit_receive(dev, reg, sizeof(reg), &ver, 1, 50) == ESP_OK) {
                last = ver;
                if (ver == 1) found = LCD_CTRL_ST7121;
                else if (ver == 3) found = LCD_CTRL_ST7123;
            }
        } else if (i2c_master_probe(bus, GT911_ADDR, 20) == ESP_OK) {
            found = LCD_CTRL_ILI9881C;
        }
        if (found == LCD_CTRL_UNKNOWN) vTaskDelay(pdMS_TO_TICKS(20));
    }
    if (dev) i2c_master_bus_rm_device(dev);
    if (found == LCD_CTRL_UNKNOWN) {
        if (st_seen) {
            ESP_LOGW(TAG, "touch at 0x%02X, firmware %d: taking it for an ST7123", ST_TOUCH_ADDR, last);
            found = LCD_CTRL_ST7123;
        } else {
            ESP_LOGW(TAG, "no touch controller answered: taking the panel for an ST7121");
            found = LCD_CTRL_ST7121;
        }
    } else {
        ESP_LOGI(TAG, "panel: %s (touch firmware %d)", TIMING[found].name, last);
    }
    return found;
}

static esp_err_t backlight_init(void)
{
    const ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LCD_LEDC_DUTY_RES,
        .timer_num = LCD_LEDC_TIMER,
        .freq_hz = LCD_LEDC_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_RETURN_ON_ERROR(ledc_timer_config(&timer), TAG, "ledc timer");

    const ledc_channel_config_t ch = {
        .gpio_num = LCD_BACKLIGHT_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LCD_LEDC_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LCD_LEDC_TIMER,
        .duty = 0,                      /* dark until the panel is up */
        .hpoint = 0,
    };
    return ledc_channel_config(&ch);
}

esp_err_t lcd_backlight_set(int percent)
{
    percent = percent < 0 ? 0 : (percent > 100 ? 100 : percent);
    const uint32_t duty = (LCD_LEDC_DUTY_MAX * percent) / 100;
    ESP_RETURN_ON_ERROR(ledc_set_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CHANNEL, duty),
                        TAG, "duty");
    return ledc_update_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CHANNEL);
}

/* The backlight in counts, 0..LCD_LEDC_DUTY_MAX, for the fade, which
 * needs finer steps than whole percent. */
esp_err_t lcd_backlight_set_counts(uint32_t duty)
{
    if (duty > LCD_LEDC_DUTY_MAX) duty = LCD_LEDC_DUTY_MAX;
    ESP_RETURN_ON_ERROR(ledc_set_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CHANNEL, duty),
                        TAG, "duty");
    return ledc_update_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CHANNEL);
}

/*
 * Give the DPI scanout first claim on the AXI interconnect.
 *
 * Every earlier lever here was on the demand side (pixel clock, blit
 * banding, keeping SDMMC DMA out of PSRAM) or the supply side (PSRAM
 * speed, L2 geometry). None of them touched arbitration, and that is the
 * one that decides who waits when two masters want PSRAM in the same
 * cycle. IDF never programs it: every master's AXI QoS reset value is 0,
 * so the ICM round-robins, and the DPI's DW-GDMA channel -- the one
 * master that cannot wait -- queues behind the cache (CPU PNG decode,
 * memcpy into the shadow buffer), DMA2D (gfx_blit) and the aggregate CPU
 * port (USB host, EMAC, SDMMC/SDIO DMA into PSRAM) on equal terms.
 *
 * The two underruns in the netstream capture landed with nothing on the
 * UI side happening: that is background DMA from USB-ECM and esp_hosted
 * packet buffers, both in PSRAM, colliding with scanout. Bandwidth is
 * nowhere near exhausted (105 MB/s of scanout against a 200 MHz x16 bus);
 * what is missing is priority.
 *
 * Higher QoS wins arbitration. DW-GDMA is raised on both master ports,
 * since which port the DPI channel lands on is the driver's choice, and
 * only on reads -- scanout never writes. Everything else stays at 0, so
 * nothing is starved: the DPI only asks for 1 KB-ish bursts when the
 * bridge FIFO drops under its threshold, and otherwise gets out of the
 * way. Nothing else in this firmware uses DW-GDMA.
 */
#define DPI_AXI_READ_QOS        (15)

static void dpi_axi_priority(void)
{
    axi_icm_ll_set_dw_gdma_qos_arbiter_prio(0, 0, DPI_AXI_READ_QOS);
    axi_icm_ll_set_dw_gdma_qos_arbiter_prio(1, 0, DPI_AXI_READ_QOS);
    ESP_LOGI(TAG, "AXI QoS: DW-GDMA read %d, cache/CPU/DMA2D 0",
             DPI_AXI_READ_QOS);
}

static esp_err_t panel_init(void)
{
    esp_ldo_channel_handle_t phy_ldo = NULL;
    esp_lcd_dsi_bus_handle_t dsi = NULL;
    esp_lcd_panel_io_handle_t io = NULL;

    s_ctrl = detect();
    const panel_timing_t *tm = &TIMING[s_ctrl];

    const esp_ldo_channel_config_t ldo = {
        .chan_id = DSI_PHY_LDO_CHAN,
        .voltage_mv = DSI_PHY_LDO_VOLTAGE_MV,
    };
    ESP_RETURN_ON_ERROR(esp_ldo_acquire_channel(&ldo, &phy_ldo), TAG, "phy ldo");

    const esp_lcd_dsi_bus_config_t bus = {
        .bus_id = 0,
        .num_data_lanes = DSI_DATA_LANES,
        .phy_clk_src = MIPI_DSI_PHY_CLK_SRC_DEFAULT,
        .lane_bit_rate_mbps = tm->lane_mbps,
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_dsi_bus(&bus, &dsi), TAG, "dsi bus");

    const esp_lcd_dbi_io_config_t dbi = {
        .virtual_channel = 0, .lcd_cmd_bits = 8, .lcd_param_bits = 8,
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_dbi(dsi, &dbi, &io), TAG, "panel io");

    esp_lcd_dpi_panel_config_t dpi = {
        .virtual_channel = 0,
        .dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT,
        .dpi_clock_freq_mhz = tm->dpi_mhz,
        .in_color_format = DPI_COLOR_FORMAT,
        .num_fbs = 1,
        .video_timing = {
            .h_size = LCD_H_RES, .v_size = LCD_V_RES,
            .hsync_pulse_width = tm->hpw, .hsync_back_porch = tm->hbp, .hsync_front_porch = tm->hfp,
            .vsync_pulse_width = tm->vpw, .vsync_back_porch = tm->vbp, .vsync_front_porch = tm->vfp,
        },
    };

    st7121_vendor_config_t v7121 = {
        .init_cmds = NULL, .init_cmds_size = 0,
        .mipi_config = { .dsi_bus = dsi, .dpi_config = &dpi },
    };
    ili9881c_vendor_config_t v9881 = {
        .init_cmds = disp_init_data_ili9881c,
        .init_cmds_size = sizeof(disp_init_data_ili9881c) / sizeof(disp_init_data_ili9881c[0]),
        .mipi_config = { .dsi_bus = dsi, .dpi_config = &dpi, .lane_num = DSI_DATA_LANES },
    };
    st7123_vendor_config_t v7123 = {
        .init_cmds = disp_init_data_st7123,
        .init_cmds_size = sizeof(disp_init_data_st7123) / sizeof(disp_init_data_st7123[0]),
        .mipi_config = { .dsi_bus = dsi, .dpi_config = &dpi },
    };
    esp_lcd_panel_dev_config_t pcfg = {
        .reset_gpio_num = -1,           /* released via expander P4 */
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .data_endian = LCD_RGB_DATA_ENDIAN_LITTLE,
        .bits_per_pixel = LCD_BITS_PER_PIXEL,
    };
    switch (s_ctrl) {
    case LCD_CTRL_ILI9881C:
        pcfg.vendor_config = &v9881;
        ESP_RETURN_ON_ERROR(esp_lcd_new_panel_ili9881c(io, &pcfg, &s_panel), TAG, "ili9881c");
        break;
    case LCD_CTRL_ST7123:
        pcfg.vendor_config = &v7123;
        ESP_RETURN_ON_ERROR(esp_lcd_new_panel_st7123(io, &pcfg, &s_panel), TAG, "st7123");
        break;
    default:
        pcfg.vendor_config = &v7121;
        ESP_RETURN_ON_ERROR(esp_lcd_new_panel_st7121(io, &pcfg, &s_panel), TAG, "st7121");
        break;
    }
    ESP_RETURN_ON_ERROR(esp_lcd_dpi_panel_enable_dma2d(s_panel), TAG, "dma2d");
    dpi_axi_priority();
    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(s_panel), TAG, "reset");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_init(s_panel), TAG, "init");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_disp_on_off(s_panel, true), TAG, "disp on");
    ESP_LOGI(TAG, "%s initialised (%dx%d), %u MHz, %u Mbps a lane", tm->name, LCD_H_RES,
             LCD_V_RES, (unsigned)tm->dpi_mhz, (unsigned)tm->lane_mbps);
    return ESP_OK;
}

esp_err_t lcd_init(esp_lcd_panel_handle_t *out)
{
    /* Again is not an error: an app a launcher started on the panel it
     * had already brought up (feckless-abi-for-m5tab5) calls this as it
     * would at boot. The panel, and the backlight where it was, stay. */
    if (s_panel) {
        if (out) *out = s_panel;
        return ESP_OK;
    }
    ESP_RETURN_ON_ERROR(backlight_init(), TAG, "backlight");
    ESP_RETURN_ON_ERROR(panel_init(), TAG, "panel");
    if (out) *out = s_panel;
    return ESP_OK;
}

esp_lcd_panel_handle_t lcd_panel(void)
{
    return s_panel;
}

lcd_controller_t lcd_controller(void)
{
    return s_panel ? s_ctrl : LCD_CTRL_UNKNOWN;
}

const char *lcd_controller_name(void)
{
    return s_panel && s_ctrl != LCD_CTRL_UNKNOWN ? TIMING[s_ctrl].name : "none";
}
