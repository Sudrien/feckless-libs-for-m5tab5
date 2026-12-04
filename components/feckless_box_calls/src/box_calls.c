/* SPDX-License-Identifier: MIT
 *
 * See feckless_box_calls.h. Each handler gets the app's a0..a6 (args[]),
 * the eighth argument through feckless_umode_arg(), and returns its result
 * in *ret (and a1, for 64 bits, through feckless_umode_ret64()).
 *
 * A pointer that fails its check is an error result, as a bad argument would
 * be from any library -- not the end of the app: the PMP already stops the
 * app reaching the host's memory, and this stops the host being talked into
 * it on the app's behalf.
 */
#include "feckless_box_calls.h"

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

#include "esp_err.h"
#include "esp_heap_caps.h"     /* u-feckless-0082 */
#include "esp_log.h"
#include "esp_random.h"        /* u-feckless-0048 */
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "feckless_abi.h"
#include "ark12.h"
#include "gfx.h"
#include "lcd.h"
#include "tab5io.h"
#include "touch.h"

#include "feckless_umode.h"
#include "feckless_umode_load.h"

#include "box_calls_priv.h"

#define TOKEN_PANEL  BOX_TOKEN_PANEL
#define TOKEN_BUS    BOX_TOKEN_BUS

#define TAG_MAX      64u
#define LOG_MAX      512u
#define DELAY_US_MAX 100000u        /* esp_rom_delay_us busy-waits in M-mode */

/* ---- libgcc's value helpers ---------------------------------------------
 * The ones that cannot link into an app (they reach __clz_tab absolutely,
 * u-feckless-0005). On ilp32f a double and a 64-bit integer travel in a pair
 * of integer registers, low word first; nothing here is a pointer. The ones
 * that take or return a float (__extendsfdf2, __fixsfdi, __fixunssfdi,
 * __floatdisf, __floatundisf) pass it in fa0, which the trap does not save:
 * they are not here, but in the app (feckless_box_libc, u-feckless-0027).
 *
 * Since u-feckless-0036 an app built against feckless_box_libc has its own
 * double arithmetic, integer conversions and bit counts, and imports none
 * of those, since u-feckless-0038 none of the four 64-bit divisions, and
 * since u-feckless-0041 none of the double libm names. They all stay in
 * this table for an ELF built before that. */

static double d_of(uint32_t lo, uint32_t hi)
{
    const uint64_t u = (uint64_t)hi << 32 | lo;
    double d;
    memcpy(&d, &u, sizeof d);
    return d;
}

static uint64_t u_of_d(double d)
{
    uint64_t u;
    memcpy(&u, &d, sizeof u);
    return u;
}

#define U64(lo, hi) ((uint64_t)(hi) << 32 | (lo))

H(c_adddf3) { feckless_umode_ret64(w, u_of_d(d_of(a[0], a[1]) + d_of(a[2], a[3])), ret); return true; }
H(c_subdf3) { feckless_umode_ret64(w, u_of_d(d_of(a[0], a[1]) - d_of(a[2], a[3])), ret); return true; }
H(c_muldf3) { feckless_umode_ret64(w, u_of_d(d_of(a[0], a[1]) * d_of(a[2], a[3])), ret); return true; }
H(c_divdf3) { feckless_umode_ret64(w, u_of_d(d_of(a[0], a[1]) / d_of(a[2], a[3])), ret); return true; }

/* RISC-V's own answers where C has none: x/0 is all ones, x%0 is x, and
 * INT64_MIN/-1 is INT64_MIN with remainder 0. */
H(c_divdi3)
{
    const int64_t x = (int64_t)U64(a[0], a[1]), y = (int64_t)U64(a[2], a[3]);
    const int64_t q = y == 0 ? -1 : (x == INT64_MIN && y == -1) ? INT64_MIN : x / y;
    feckless_umode_ret64(w, (uint64_t)q, ret);
    return true;
}
H(c_moddi3)
{
    const int64_t x = (int64_t)U64(a[0], a[1]), y = (int64_t)U64(a[2], a[3]);
    const int64_t r = y == 0 ? x : (x == INT64_MIN && y == -1) ? 0 : x % y;
    feckless_umode_ret64(w, (uint64_t)r, ret);
    return true;
}
H(c_udivdi3)
{
    const uint64_t x = U64(a[0], a[1]), y = U64(a[2], a[3]);
    feckless_umode_ret64(w, y == 0 ? UINT64_MAX : x / y, ret);
    return true;
}
H(c_umoddi3)
{
    const uint64_t x = U64(a[0], a[1]), y = U64(a[2], a[3]);
    feckless_umode_ret64(w, y == 0 ? x : x % y, ret);
    return true;
}
H(c_floatsidf) { feckless_umode_ret64(w, u_of_d((double)(int32_t)a[0]), ret); return true; }
H(c_floatunsidf) { feckless_umode_ret64(w, u_of_d((double)a[0]), ret); return true; }
H(c_floatdidf) { feckless_umode_ret64(w, u_of_d((double)(int64_t)U64(a[0], a[1])), ret); return true; }
H(c_floatundidf) { feckless_umode_ret64(w, u_of_d((double)U64(a[0], a[1])), ret); return true; }
/* libgcc leaves 0 undefined; 32 (64) is what the instructions give. */
H(c_clzsi2) { (void)w; *ret = a[0] ? (uint32_t)__builtin_clz(a[0]) : 32; return true; }
H(c_ctzsi2) { (void)w; *ret = a[0] ? (uint32_t)__builtin_ctz(a[0]) : 32; return true; }
H(c_clzdi2)
{
    (void)w;
    const uint64_t x = U64(a[0], a[1]);
    *ret = x ? (uint32_t)__builtin_clzll(x) : 64;
    return true;
}

/* ---- double-precision maths (u-feckless-0025) ------------------------------
 * The P4 has single-precision float only, so a double is soft-float either
 * way; feckless_box_libc's maths are float. These are the ABI's double libm
 * names (exports.txt), answered by the host's libm: values in and out, in
 * register pairs, as the libgcc helpers above. esp-dsp's set-up calls sqrt(). */

#define D1(n) H(c_##n) { feckless_umode_ret64(w, u_of_d(n(d_of(a[0], a[1]))), ret); return true; }
#define D2(n) H(c_##n) { feckless_umode_ret64(w, u_of_d(n(d_of(a[0], a[1]), d_of(a[2], a[3]))), ret); return true; }
D1(sqrt) D1(sin) D1(cos) D1(tan) D1(asin) D1(acos) D1(atan) D1(sinh) D1(asinh)
D1(exp) D1(log) D1(log10) D1(floor) D1(ceil) D1(round) D1(fabs)
D2(atan2) D2(pow) D2(fmod)
H(c_ldexp) { feckless_umode_ret64(w, u_of_d(ldexp(d_of(a[0], a[1]), (int)a[2])), ret); return true; }
/* long is 32 bits on both sides */
H(c_lround) { (void)w; *ret = (uint32_t)lround(d_of(a[0], a[1])); return true; }

/* ---- console, time, log -------------------------------------------------- */

H(c_putchar) { (void)w; *ret = (uint32_t)putchar((int)(a[0] & 0xff)); return true; }
H(c_puts)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)puts(s) : (uint32_t)EOF;
    return true;
}
H(c_vTaskDelay) { (void)w; vTaskDelay((TickType_t)a[0]); *ret = 0; return true; }
H(c_esp_timer_get_time) { (void)a; feckless_umode_ret64(w, (uint64_t)esp_timer_get_time(), ret); return true; }
H(c_esp_log_timestamp) { (void)w; (void)a; *ret = esp_log_timestamp(); return true; }
H(c_esp_rom_delay_us)
{
    (void)w;
    esp_rom_delay_us(a[0] < DELAY_US_MAX ? a[0] : DELAY_US_MAX);
    *ret = 0;
    return true;
}
/* time_t is 64 bits on both sides (one picolibc). */
H(c_time)
{
    const time_t t = time(NULL);
    if (a[0]) {
        if (!ok_ptr(w, a[0], sizeof t)) {
            feckless_umode_ret64(w, (uint64_t)(int64_t)-1, ret);
            return true;
        }
        memcpy((void *)(uintptr_t)a[0], &t, sizeof t);
    }
    feckless_umode_ret64(w, (uint64_t)(int64_t)t, ret);
    return true;
}
H(c_gettimeofday)
{
    struct timeval tv;
    if (a[0] && !ok_ptr(w, a[0], sizeof tv)) {
        *ret = (uint32_t)-1;
        return true;
    }
    const int r = gettimeofday(&tv, NULL);      /* the app's tz, a[1], is ignored, as picolibc's is */
    if (r == 0 && a[0]) {
        memcpy((void *)(uintptr_t)a[0], &tv, sizeof tv);
    }
    *ret = (uint32_t)r;
    return true;
}
/* feckless_box_libc's esp_log() and esp_log_write() format the line in the
 * app; this writes it. Copied first: the host formats from its own memory. */
H(c_feckless_box_log)
{
    char tag[TAG_MAX + 1], msg[LOG_MAX + 1];
    const int tl = feckless_umode_strlen(w, (uintptr_t)a[2], TAG_MAX + 1);
    int ml = feckless_umode_strlen(w, (uintptr_t)a[3], FECKLESS_BOX_STR_MAX);
    *ret = 0;
    if (tl < 0 || ml < 0) {
        return true;                            /* a log line is not worth ending the app over */
    }
    memcpy(tag, (const void *)(uintptr_t)a[2], (size_t)tl + 1);
    if ((uint32_t)ml > LOG_MAX) {
        ml = LOG_MAX;
    }
    memcpy(msg, (const void *)(uintptr_t)a[3], (size_t)ml);
    msg[ml] = '\0';
    if (a[0] == 0) {
        esp_log_config_t cfg;
        cfg.data = a[1];
        esp_log(cfg, tag, "%s", msg);
    } else {
        esp_log_write((esp_log_level_t)(a[1] & ESP_LOG_CONFIG_LEVEL_MASK), tag, "%s", msg);
    }
    return true;
}

/* u-feckless-0023: a thread. (fn, name, stack bytes, param, prio, handle *,
 * core), as IDF's; the name is the host's own ("box_tN"), and the handle a
 * number, 1 + the slot -- which nothing takes back yet (vTaskDelete(NULL)
 * is feckless_box_libc's, and ends the calling thread).
 * u-feckless-0045: the app's name is kept for pcTaskGetName(), and
 * tskNO_AFFINITY is the caller's core (box_rtos.c says why). */
H(c_xTaskCreatePinnedToCore)
{
    if (a[5] && !ok_ptr(w, a[5], 4)) {
        *ret = (uint32_t)-1;                    /* errCOULD_NOT_ALLOCATE_REQUIRED_MEMORY */
        return true;
    }
    uint32_t id = 0;
    const esp_err_t e = feckless_umode_app_spawn(feckless_umode_app_loaded(), a[0], a[3], a[2],
                                                 (int)a[4], box_rtos_core((int)a[6]), &id);
    if (e != ESP_OK) {
        ESP_LOGE("box", "xTaskCreatePinnedToCore: %s", esp_err_to_name(e));
        *ret = (uint32_t)-1;
        return true;
    }
    box_rtos_named(w, id, a[1]);
    if (a[5]) {
        memcpy((void *)(uintptr_t)a[5], &id, 4);
    }
    *ret = 1;                                   /* pdPASS */
    return true;
}

/* u-feckless-0026: the host's name for an error, copied into the box -- the
 * host's string is outside it. One box copy per code, kept for the app's
 * life, so a pointer the app holds stays the name it was; ERR_NAMES codes,
 * then the last buffer is reused. */
#define ERR_NAMES    16
#define ERR_NAME_MAX 48u
static struct { uint32_t code, at; } s_err_name[ERR_NAMES];
static int s_err_names;

H(c_esp_err_to_name)
{
    for (int i = 0; i < s_err_names; i++) {
        if (s_err_name[i].code == a[0] && feckless_box_len(box_of_win(w), s_err_name[i].at) == ERR_NAME_MAX) {
            *ret = s_err_name[i].at;
            return true;
        }
    }
    int i = s_err_names < ERR_NAMES ? s_err_names++ : ERR_NAMES - 1;
    if (!s_err_name[i].at || feckless_box_len(box_of_win(w), s_err_name[i].at) != ERR_NAME_MAX) {
        s_err_name[i].at = (uint32_t)feckless_box_alloc(box_of_win(w), ERR_NAME_MAX);
    }
    if (!s_err_name[i].at) {
        *ret = 0;
        return true;
    }
    s_err_name[i].code = a[0];
    char *d = (char *)(uintptr_t)s_err_name[i].at;
    strncpy(d, esp_err_to_name((esp_err_t)a[0]), ERR_NAME_MAX - 1);
    d[ERR_NAME_MAX - 1] = '\0';
    *ret = s_err_name[i].at;
    return true;
}

/* ---- the app gives up -------------------------------------------------
 * ESP_ERROR_CHECK(), abort() and assert() end the app, not the launcher: the
 * reason is logged (strings checked and copied) and the handler returns
 * false, so the window ends with FECKLESS_UMODE_END_KILLED. */

static void copy_str(const win_t *w, uint32_t p, char *out, size_t cap)
{
    const int n = feckless_umode_strlen(w, (uintptr_t)p, (uint32_t)cap);
    if (n < 0) {
        snprintf(out, cap, "?");
        return;
    }
    memcpy(out, (const void *)(uintptr_t)p, (size_t)n + 1);
}

/* _esp_error_check_failed(rc, file, line, function, expression) */
H(c__esp_error_check_failed)
{
    char file[96], fn[64], expr[128];
    copy_str(w, a[1], file, sizeof file);
    copy_str(w, a[3], fn, sizeof fn);
    copy_str(w, a[4], expr, sizeof expr);
    ESP_LOGE("box", "ESP_ERROR_CHECK failed: 0x%x at %s:%d in %s(): %s", (unsigned)a[0], file,
             (int)a[2], fn, expr);
    *ret = 0;
    return false;
}
H(c_abort)
{
    (void)a;
    ESP_LOGE("box", "the app called abort() at pc 0x%08x", (unsigned)w->ctx.pc);
    *ret = 0;
    return false;
}
/* __assert_func(file, line, function, expression) */
H(c___assert_func)
{
    char file[96], fn[64], expr[128];
    copy_str(w, a[0], file, sizeof file);
    copy_str(w, a[2], fn, sizeof fn);
    copy_str(w, a[3], expr, sizeof expr);
    ESP_LOGE("box", "assert failed: %s:%d in %s(): %s", file, (int)a[1], fn, expr);
    *ret = 0;
    return false;
}
H(c_esp_log_level_get)
{
    const char *tag = str(w, a[0], TAG_MAX + 1);
    *ret = tag ? (uint32_t)esp_log_level_get(tag) : (uint32_t)ESP_LOG_NONE;
    return true;
}
/* The app's own tags; it can quieten the launcher's too, which is noise and
 * not a hazard. "*" is refused: that is the launcher's default for every tag. */
H(c_esp_log_level_set)
{
    const char *tag = str(w, a[0], TAG_MAX + 1);
    if (tag && strcmp(tag, "*") != 0) {
        esp_log_level_set(tag, (esp_log_level_t)(a[1] & ESP_LOG_CONFIG_LEVEL_MASK));
    }
    *ret = 0;
    return true;
}

/* ---- the board, the panel, gfx, touch ------------------------------------
 * The launcher brought them up; an app's init calls them again, which the
 * libraries allow (feckless_abi's README), and gets numbers for the handles. */

static esp_lcd_panel_handle_t s_panel;

H(c_tab5io_init) { (void)w; (void)a; *ret = (uint32_t)tab5io_init(); return true; }
H(c_tab5io_bus) { (void)w; (void)a; *ret = TOKEN_BUS; return true; }
/* u-feckless-0021: the I/O expanders, for audio_out_init() and
 * usbhost_init() (box_audio.c), which take the tokens back. */
H(c_tab5io_exp1) { (void)w; (void)a; *ret = BOX_TOKEN_EXP1; return true; }
H(c_tab5io_exp2) { (void)w; (void)a; *ret = BOX_TOKEN_EXP2; return true; }
H(c_touch_present) { (void)w; (void)a; *ret = touch_present(); return true; }
H(c_touch_set_rotation) { (void)w; touch_set_rotation((int)a[0]); *ret = 0; return true; }
H(c_lcd_init)
{
    if (!ok_ptr(w, a[0], 4)) {
        *ret = (uint32_t)ESP_ERR_INVALID_ARG;
        return true;
    }
    const esp_err_t e = lcd_init(&s_panel);
    if (e == ESP_OK) {
        const uint32_t t = TOKEN_PANEL;
        memcpy((void *)(uintptr_t)a[0], &t, 4);
    }
    *ret = (uint32_t)e;
    return true;
}
H(c_gfx_init)
{
    (void)w;
    *ret = (a[0] == TOKEN_PANEL && s_panel) ? (uint32_t)gfx_init(s_panel, (int)a[1], (int)a[2])
                                           : (uint32_t)ESP_ERR_INVALID_ARG;
    return true;
}
H(c_touch_init)
{
    (void)w;
    *ret = a[0] == TOKEN_BUS ? (uint32_t)touch_init(tab5io_bus(), (int)a[1], (int)a[2])
                             : (uint32_t)ESP_ERR_INVALID_ARG;
    return true;
}
H(c_lcd_backlight_set) { (void)w; *ret = (uint32_t)lcd_backlight_set((int)a[0]); return true; }
H(c_touch_get)
{
    if (!ok_ptr(w, a[0], sizeof(int)) || !ok_ptr(w, a[1], sizeof(int))) {
        *ret = 0;
        return true;
    }
    int x = 0, y = 0;
    const bool down = touch_get(&x, &y);
    memcpy((void *)(uintptr_t)a[0], &x, sizeof x);
    memcpy((void *)(uintptr_t)a[1], &y, sizeof y);
    *ret = down;
    return true;
}
/* u-feckless-0022: the framebuffer, to draw into in place. Its address is
 * the host's, outside the box, so the first call grants the app that range
 * -- read and write, never execute -- on top of its box, for as long as it
 * is loaded (feckless_umode_app_grant()). gfx's buffer is allocated on the
 * PMP's 128-byte granule and is a whole number of them (720 x 1280 x 2), so
 * the grant is exactly the buffer. NULL if there is no framebuffer yet or
 * the grant was refused: the app then cannot draw in place, and says so. */
static uint32_t s_fb_granted;           /* u-feckless-0030: the buffer already granted */

H(c_gfx_fb)
{
    (void)w; (void)a;
    uint16_t *fb = gfx_fb();
    *ret = 0;
    if (!fb) {
        return true;
    }
    if ((uint32_t)(uintptr_t)fb == s_fb_granted) {
        *ret = s_fb_granted;                /* granted before: no grant to ask for again */
        return true;
    }
    const uint32_t lo = (uint32_t)(uintptr_t)fb;
    const uint32_t hi = lo + (uint32_t)gfx_w() * (uint32_t)gfx_h() * (uint32_t)sizeof(uint16_t);
    const esp_err_t e = feckless_umode_app_grant(feckless_umode_app_loaded(), lo, hi,
                                                 FECKLESS_UMODE_R | FECKLESS_UMODE_W);
    if (e != ESP_OK) {
        ESP_LOGE("box", "gfx_fb: the framebuffer could not be granted: %s", esp_err_to_name(e));
        return true;
    }
    s_fb_granted = lo;
    *ret = lo;
    return true;
}
H(c_gfx_w) { (void)w; (void)a; *ret = (uint32_t)gfx_w(); return true; }
H(c_gfx_h) { (void)w; (void)a; *ret = (uint32_t)gfx_h(); return true; }
H(c_gfx_fill_rect) { (void)w; gfx_fill_rect((int)a[0], (int)a[1], (int)a[2], (int)a[3], (uint16_t)a[4]); *ret = 0; return true; }
H(c_gfx_fill_circle) { (void)w; gfx_fill_circle((int)a[0], (int)a[1], (int)a[2], (uint16_t)a[3]); *ret = 0; return true; }
H(c_gfx_blit) { (void)w; gfx_blit((int)a[0], (int)a[1]); *ret = 0; return true; }
H(c_gfx_draw_text)
{
    const char *s = str(w, a[2], FECKLESS_BOX_STR_MAX);
    if (s) {
        gfx_draw_text((int)a[0], (int)a[1], s, (int)a[3], (int)a[4], (uint16_t)a[5]);
    }
    *ret = 0;
    return true;
}
H(c_gfx_text_w)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)gfx_text_w(s, (int)a[1]) : 0;
    return true;
}
/* u-feckless-0051: styled text (9006, 9008), as Jinxed Writer draws its
 * markdown: (x, y, s, scale, max_w, colour, style), seven arguments. */
H(c_gfx_draw_text_style)
{
    const char *s = str(w, a[2], FECKLESS_BOX_STR_MAX);
    if (s) {
        gfx_draw_text_style((int)a[0], (int)a[1], s, (int)a[3], (int)a[4], (uint16_t)a[5], (unsigned)a[6]);
    }
    *ret = 0;
    return true;
}
H(c_gfx_text_w_style)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)gfx_text_w_style(s, (int)a[1], (unsigned)a[2]) : 0;
    return true;
}
H(c_gfx_wrap_line)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    if (!s || (a[3] && !ok_ptr(w, a[3], 4))) {
        *ret = 0;
        return true;
    }
    const char *next = s;
    *ret = (uint32_t)gfx_wrap_line(s, (int)a[1], (int)a[2], a[3] ? &next : NULL);
    if (a[3]) {
        /* Inside the app's own string: gfx_wrap_line only moves along it. */
        const uint32_t p = (uint32_t)(uintptr_t)next;
        memcpy((void *)(uintptr_t)a[3], &p, 4);
    }
    return true;
}
H(c_gfx_draw_para)
{
    bool ok = true;
    const uint32_t c = feckless_umode_arg(w, 7, &ok);   /* the eighth: from t0 */
    const char *s = str(w, a[2], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)gfx_draw_para((int)a[0], (int)a[1], s, (int)a[3], (int)a[4], (int)a[5],
                                       (int)a[6], (uint16_t)c)
             : 0;
    return true;
}

/* ---- more of gfx, the backlight, touch (u-feckless-0046) -----------------
 * The rest of what Defeatist's screens draw with. Strings are the app's,
 * checked to end inside the box, as gfx_draw_text()'s are; the polygon's
 * points are copied out first, so the app cannot change them under gfx. */

H(c_gfx_set_filter) { (void)w; gfx_set_filter((int)a[0]); *ret = 0; return true; }
H(c_gfx_filter) { (void)w; (void)a; *ret = (uint32_t)gfx_filter(); return true; }
H(c_gfx_blit_err) { (void)w; *ret = (uint32_t)gfx_blit_err((int)a[0], (int)a[1]); return true; }
H(c_gfx_set_rotation) { (void)w; gfx_set_rotation((int)a[0]); *ret = 0; return true; }
/* u-feckless-0059: one pixel, clipped by gfx as its rectangles are; and the
 * angle gfx_set_rotation() left. A trap a pixel: an app with many to set
 * writes them through gfx_fb(). */
H(c_gfx_px) { (void)w; gfx_px((int)a[0], (int)a[1], (uint16_t)a[2]); *ret = 0; return true; }
H(c_gfx_rotation) { (void)w; (void)a; *ret = (uint32_t)gfx_rotation(); return true; }
/* (xy *, n points, colour): at most GFX_POLY_MAX_PTS */
H(c_gfx_fill_poly)
{
    int xy[2 * GFX_POLY_MAX_PTS];
    const uint32_t n = a[1];
    *ret = 0;
    if (n == 0 || n > GFX_POLY_MAX_PTS || !ok_ptr(w, a[0], n * 2u * (uint32_t)sizeof(int))) {
        return true;
    }
    memcpy(xy, (const void *)(uintptr_t)a[0], n * 2u * sizeof(int));
    gfx_fill_poly(xy, (int)n, (uint16_t)a[2]);
    return true;
}
H(c_gfx_fill_star) { (void)w; gfx_fill_star((int)a[0], (int)a[1], (int)a[2], (uint16_t)a[3]); *ret = 0; return true; }
H(c_gfx_draw_spinner)
{
    (void)w;
    gfx_draw_spinner((int)a[0], (int)a[1], (int)a[2], a[3], (uint16_t)a[4], (uint16_t)a[5]);
    *ret = 0;
    return true;
}
/* (out *, out_len, seconds, negative): formatted here, copied into out */
H(c_gfx_time_text)
{
    char t[GFX_TIME_TEXT_MAX];
    const uint32_t len = a[1] < sizeof t ? a[1] : (uint32_t)sizeof t;
    if (len == 0 || !ok_ptr(w, a[0], len)) {
        *ret = 0;
        return true;
    }
    gfx_time_text(t, len, a[2], a[3] != 0);
    memcpy((void *)(uintptr_t)a[0], t, strnlen(t, len - 1) + 1);
    *ret = a[0];
    return true;
}
H(c_gfx_time_text_w)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)gfx_time_text_w(s, (int)a[1]) : 0;
    return true;
}
H(c_gfx_draw_time_text)
{
    const char *s = str(w, a[2], FECKLESS_BOX_STR_MAX);
    if (s) gfx_draw_time_text((int)a[0], (int)a[1], s, (int)a[3], (uint16_t)a[4]);
    *ret = 0;
    return true;
}
H(c_gfx_draw_text_tail)
{
    const char *s = str(w, a[2], FECKLESS_BOX_STR_MAX);
    if (s) gfx_draw_text_tail((int)a[0], (int)a[1], s, (int)a[3], (int)a[4], (uint16_t)a[5]);
    *ret = 0;
    return true;
}
/* (x, y, win_x, win_w, s, scale, colour) */
H(c_gfx_draw_text_clipped)
{
    const char *s = str(w, a[4], FECKLESS_BOX_STR_MAX);
    if (s) gfx_draw_text_clipped((int)a[0], (int)a[1], (int)a[2], (int)a[3], s, (int)a[5], (uint16_t)a[6]);
    *ret = 0;
    return true;
}
/* 9026: the card's fonts. Loading reads the files with the host's stdio,
 * as the box's own fopen() does; an app that takes storage_io's lease
 * for its reads takes it around this too. */
H(c_gfx_font_load)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)gfx_font_load(s) : (uint32_t)ESP_ERR_INVALID_ARG;
    return true;
}
H(c_gfx_font_loaded) { (void)w; (void)a; *ret = gfx_font_loaded(); return true; }
H(c_gfx_font_wanted) { (void)w; (void)a; *ret = gfx_font_wanted(); return true; }
H(c_gfx_font_wanted_clear) { (void)w; (void)a; gfx_font_wanted_clear(); *ret = 0; return true; }
H(c_gfx_text_rtl)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? gfx_text_rtl(s) : false;
    return true;
}
H(c_gfx_para_rows)
{
    const char *s = str(w, a[0], FECKLESS_BOX_STR_MAX);
    *ret = s ? (uint32_t)gfx_para_rows(s, (int)a[1], (int)a[2]) : 0;
    return true;
}
H(c_lcd_backlight_set_counts) { (void)w; *ret = (uint32_t)lcd_backlight_set_counts(a[0]); return true; }
H(c_touch_swallow) { (void)w; (void)a; touch_swallow(); *ret = 0; return true; }

/* ---- randomness, the clock, a restart (u-feckless-0048) ------------------ */

H(c_esp_random) { (void)w; (void)a; *ret = esp_random(); return true; }
/* (buf *, len) */
H(c_esp_fill_random)
{
    if (ok_ptr(w, a[0], a[1])) {
        esp_fill_random((void *)(uintptr_t)a[0], a[1]);
    }
    *ret = 0;
    return true;
}
/* (const struct timeval *, tz): the launcher's clock. An app that keeps the
 * time from the RTC or the network sets it, as the trusted path lets it. */
H(c_settimeofday)
{
    struct timeval tv;
    if (!a[0] || !ok_ptr(w, a[0], sizeof tv)) {
        *ret = (uint32_t)-1;
        return true;
    }
    memcpy(&tv, (const void *)(uintptr_t)a[0], sizeof tv);
    *ret = (uint32_t)settimeofday(&tv, NULL);
    return true;
}
/* A boxed app restarts by ending: the launcher is what comes back, and
 * can run it again. Rebooting the board on an app's say-so is not the
 * box's to allow. */
/* u-feckless-0087: what the app wants done once it has ended, taken by
 * the launcher with feckless_box_calls_wish(). */
static volatile uint32_t s_wish;

H(c_feckless_box_end_wish)
{
    (void)w;
    if (a[0] <= FECKLESS_BOX_WISH_RESTART) s_wish = a[0];
    *ret = 0;
    return true;
}

feckless_box_wish_t feckless_box_calls_wish(void)
{
    const uint32_t v = s_wish;
    s_wish = FECKLESS_BOX_WISH_NONE;
    return (feckless_box_wish_t)v;
}

H(c_esp_restart)
{
    (void)a;
    ESP_LOGW("box", "the app asked for a restart (pc 0x%08x): it ends here", (unsigned)w->ctx.pc);
    *ret = 0;
    return false;
}

/* u-feckless-0082: (caps, stats *) -- the launcher's own heap for those
 * caps, in feckless_box_libc's box_heap_stats_t: what the app's
 * heap_caps_get_info(MALLOC_CAP_INTERNAL) and the like are answered with,
 * since the box's heap is PSRAM whatever the caps, and the internal RAM
 * that runs out is the launcher's. */
typedef struct {
    uint32_t total, free, largest, min_free, blocks, free_blocks;
} host_heap_t;

H(c_feckless_box_host_heap)
{
    *ret = 0;
    if (!ok_ptr(w, a[1], sizeof(host_heap_t))) return true;
    multi_heap_info_t i;
    heap_caps_get_info(&i, a[0]);
    const host_heap_t h = {
        .total = (uint32_t)(i.total_free_bytes + i.total_allocated_bytes),
        .free = (uint32_t)i.total_free_bytes,
        .largest = (uint32_t)i.largest_free_block,
        .min_free = (uint32_t)i.minimum_free_bytes,
        .blocks = (uint32_t)i.allocated_blocks,
        .free_blocks = (uint32_t)i.free_blocks,
    };
    memcpy((void *)(uintptr_t)a[1], &h, sizeof h);
    *ret = 1;
    return true;
}

/* ---- the table ----------------------------------------------------------- */

static const uint32_t s_abi_v1 = FECKLESS_ABI_VERSION;
static const uint32_t s_box_v1 = 1;

#define FNG(n) { "__" #n, c_##n, NULL, 0, FECKLESS_UMODE_CALL_UNLOCKED }   /* values only */
/* u-feckless-0021: Ark12's tables, which ark12.h's inline ark12_glyph()
 * reads in place. Copied into the box only if the app imports them
 * (feckless_umode's resolver copies a data entry on first use): about
 * 380 KB, for an app that draws its own text. */
#define DATA(n, len) { #n, NULL, n, (uint32_t)(len), 0 }

static const feckless_umode_call_t s_own[] = {
    { FECKLESS_ABI_NAME, NULL, &s_abi_v1, sizeof s_abi_v1, 0 },
    { "feckless_abi_box_v1", NULL, &s_box_v1, sizeof s_box_v1, 0 },
    FNG(adddf3), FNG(subdf3), FNG(muldf3), FNG(divdf3),
    FNG(divdi3), FNG(moddi3), FNG(udivdi3), FNG(umoddi3),
    FNG(floatsidf), FNG(floatunsidf), FNG(floatdidf), FNG(floatundidf),
    FNG(clzsi2), FNG(ctzsi2), FNG(clzdi2),
    FNU(sqrt), FNU(sin), FNU(cos), FNU(tan), FNU(asin), FNU(acos), FNU(atan), FNU(sinh),
    FNU(asinh), FNU(exp), FNU(log), FNU(log10), FNU(floor), FNU(ceil), FNU(round), FNU(fabs),
    FNU(atan2), FNU(pow), FNU(fmod), FNU(ldexp), FNU(lround),
    FN(putchar), FN(puts), FNU(vTaskDelay), FNU(esp_timer_get_time), FNU(esp_log_timestamp),
    FNU(esp_rom_delay_us), FNU(time), FNU(gettimeofday), FNU(feckless_box_log), FNU(feckless_box_host_heap),
    FN(xTaskCreatePinnedToCore), FN(esp_err_to_name),
    FN(_esp_error_check_failed), FN(abort), FN(__assert_func), FN(esp_log_level_get),
    FN(esp_log_level_set),
    FN(tab5io_init), FN(tab5io_bus), FN(lcd_init), FN(gfx_init), FN(touch_init),
    FN(lcd_backlight_set), FN(touch_get),
    FN(tab5io_exp1), FN(tab5io_exp2), FN(touch_present), FN(touch_set_rotation),
    DATA(ark12_runs, sizeof ark12_runs), DATA(ark12_flags, sizeof ark12_flags),
    DATA(ark12_ckpt, sizeof ark12_ckpt), DATA(ark12_litbase, sizeof ark12_litbase),
    DATA(ark12_lit, ARK12_LIT_BYTES), DATA(ark12_tiles, ARK12_TILES * 3u),
    FN(gfx_fill_rect), FN(gfx_fill_circle), FNU(gfx_blit),   /* u-feckless-0032: gfx has its own lock */ FN(gfx_draw_text), FN(gfx_text_w),
    FN(gfx_draw_text_style), FN(gfx_text_w_style),   /* u-feckless-0051 */
    FN(gfx_wrap_line), FN(gfx_draw_para),
    /* u-feckless-0030: unlocked -- they read gfx's state, and gfx_fb's one
     * write (s_fb_granted) is the same value from either thread. An app
     * that asks for them per column (Lothesome did, 49 000 a second) then
     * pays the trap and not the lock. */
    FNU(gfx_fb), FNU(gfx_w), FNU(gfx_h),
    /* u-feckless-0046 */
    FN(gfx_set_filter), FNU(gfx_filter), FNU(gfx_blit_err), FN(gfx_set_rotation),
    FN(gfx_fill_poly), FN(gfx_fill_star), FN(gfx_draw_spinner), FN(gfx_time_text),
    FN(gfx_time_text_w), FN(gfx_draw_time_text), FN(gfx_draw_text_tail),
    FN(gfx_draw_text_clipped), FN(gfx_text_rtl), FN(gfx_para_rows),
    FN(lcd_backlight_set_counts), FN(touch_swallow),
    /* u-feckless-0048 */
    FNU(esp_random), FNU(esp_fill_random), FN(settimeofday), FN(esp_restart),
    FN(feckless_box_end_wish),              /* u-feckless-0087 */
    /* u-feckless-0059: gfx_px reads the size gfx_set_rotation() changes, so
     * locked as that is; gfx_rotation reads one value, as gfx_w does. */
    FN(gfx_px), FNU(gfx_rotation),
    /* 9026: the card's fonts; the two that read a flag need no lock. */
    FN(gfx_font_load), FNU(gfx_font_loaded), FNU(gfx_font_wanted), FNU(gfx_font_wanted_clear),
};

#define OWN_N (sizeof s_own / sizeof s_own[0])
#define HEAP_MAX 8
#define STORAGE_MAX 64
#define AUDIO_MAX 64
#define RTOS_MAX 48
#define CODEC_MAX 8                         /* u-feckless-0052 */
#define IMAGE_MAX 8                         /* u-feckless-0065 */
#define NVS_MAX 16                          /* u-feckless-0053 */
#define CAMERA_MAX 8                        /* u-feckless-0059 */
#define DRIVERS_MAX 24                      /* u-feckless-0062 */
#define NET_MAX 40                          /* u-feckless-0071 */
#define HTTP_MAX 24                         /* u-feckless-0073 */
#define UPCALL_MAX 4                        /* u-feckless-0075 */
#define NETIF_MAX 8                         /* u-feckless-0076 */
#define HTTPD_MAX 32                        /* u-feckless-0077 */
#define CRYPTO_MAX 4                        /* u-feckless-0078 */
#define FETCH_MAX 8                         /* u-feckless-0081 */
#define WIFI_MAX 16                         /* u-feckless-0083, 0084 */
#define HID_MAX 2                           /* u-feckless-0086 */
#define KBD_MAX 5                           /* 9020 */
#define MAIL_MAX 1                          /* 9021 */
#define LAUNCHER_MAX 2                      /* 9023 */

const feckless_umode_call_t *feckless_box_calls_v1(uint32_t *n)
{
    static feckless_umode_call_t table[HEAP_MAX + OWN_N + STORAGE_MAX + AUDIO_MAX + RTOS_MAX + CODEC_MAX + IMAGE_MAX + NVS_MAX + CAMERA_MAX + DRIVERS_MAX + NET_MAX + HTTP_MAX + UPCALL_MAX + NETIF_MAX + HTTPD_MAX + CRYPTO_MAX + FETCH_MAX + WIFI_MAX + HID_MAX + KBD_MAX + MAIL_MAX + LAUNCHER_MAX];
    static uint32_t count;
    if (!count) {
        uint32_t k = 0;
        for (uint32_t i = 0; i < feckless_umode_heap_calls_n && i < HEAP_MAX; i++) {
            table[k++] = feckless_umode_heap_calls[i];
        }
        for (uint32_t i = 0; i < OWN_N; i++) {
            table[k++] = s_own[i];
        }
        for (uint32_t i = 0; i < box_storage_calls_n && i < STORAGE_MAX; i++) {
            table[k++] = box_storage_calls[i];
        }
        for (uint32_t i = 0; i < box_audio_calls_n && i < AUDIO_MAX; i++) {
            table[k++] = box_audio_calls[i];
        }
        for (uint32_t i = 0; i < box_rtos_calls_n && i < RTOS_MAX; i++) {
            table[k++] = box_rtos_calls[i];
        }
        for (uint32_t i = 0; i < box_codec_calls_n && i < CODEC_MAX; i++) {
            table[k++] = box_codec_calls[i];
        }
        for (uint32_t i = 0; i < box_image_calls_n && i < IMAGE_MAX; i++) {
            table[k++] = box_image_calls[i];
        }
        for (uint32_t i = 0; i < box_nvs_calls_n && i < NVS_MAX; i++) {
            table[k++] = box_nvs_calls[i];
        }
        for (uint32_t i = 0; i < box_camera_calls_n && i < CAMERA_MAX; i++) {
            table[k++] = box_camera_calls[i];
        }
        for (uint32_t i = 0; i < box_drivers_calls_n && i < DRIVERS_MAX; i++) {
            table[k++] = box_drivers_calls[i];
        }
        for (uint32_t i = 0; i < box_net_calls_n && i < NET_MAX; i++) {
            table[k++] = box_net_calls[i];
        }
        for (uint32_t i = 0; i < box_http_calls_n && i < HTTP_MAX; i++) {
            table[k++] = box_http_calls[i];
        }
        for (uint32_t i = 0; i < box_upcall_calls_n && i < UPCALL_MAX; i++) {
            table[k++] = box_upcall_calls[i];
        }
        for (uint32_t i = 0; i < box_netif_calls_n && i < NETIF_MAX; i++) {
            table[k++] = box_netif_calls[i];
        }
        for (uint32_t i = 0; i < box_httpd_calls_n && i < HTTPD_MAX; i++) {
            table[k++] = box_httpd_calls[i];
        }
        for (uint32_t i = 0; i < box_crypto_calls_n && i < CRYPTO_MAX; i++) {
            table[k++] = box_crypto_calls[i];
        }
        for (uint32_t i = 0; i < box_fetch_calls_n && i < FETCH_MAX; i++) {
            table[k++] = box_fetch_calls[i];
        }
        for (uint32_t i = 0; i < box_wifi_calls_n && i < WIFI_MAX; i++) {
            table[k++] = box_wifi_calls[i];
        }
        for (uint32_t i = 0; i < box_hid_calls_n && i < HID_MAX; i++) {
            table[k++] = box_hid_calls[i];
        }
        for (uint32_t i = 0; i < box_kbd_calls_n && i < KBD_MAX; i++) {
            table[k++] = box_kbd_calls[i];
        }
        for (uint32_t i = 0; i < box_mail_calls_n && i < MAIL_MAX; i++) {
            table[k++] = box_mail_calls[i];
        }
        for (uint32_t i = 0; i < box_launcher_calls_n && i < LAUNCHER_MAX; i++) {
            table[k++] = box_launcher_calls[i];
        }
        count = k;
        box_flash_init();                   /* u-feckless-0082: before any host call can want it */
    }
    *n = count;
    return table;
}

void feckless_box_calls_end(void)
{
    box_storage_end();
    box_audio_end();
    box_rtos_end();
    box_codec_end();
    box_image_end();
    box_nvs_end();
    box_camera_end();
    box_drivers_end();
    box_fetch_end();                        /* u-feckless-0081: no callbacks; its download paused */
    box_wifi_end();                         /* u-feckless-0083: the launcher's hooks back */
    box_hid_end();                          /* u-feckless-0086: presses to no one */
    box_kbd_end();                          /* 9020: keys typed for it, dropped */
    box_httpd_end();                        /* u-feckless-0077: its servers, before the sockets */
    box_http_end();                         /* u-feckless-0073: before its sockets go */
    box_net_end();                          /* u-feckless-0071 */
    box_netif_end();                        /* u-feckless-0076 */
    box_upcall_end();                       /* u-feckless-0075: after what asked for callbacks */
    memset(s_err_name, 0, sizeof s_err_name);   /* the box goes with the app */
    s_err_names = 0;
    s_fb_granted = 0;                       /* the grant goes with the app */
    s_panel = NULL;
}
