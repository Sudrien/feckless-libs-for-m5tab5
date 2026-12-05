/*
 * console.c -- see feckless_console.h. Avoidant's console.c, moved here
 * (9030): the file commands and YMODEM are the same, and what was
 * Avoidant's own -- its title, the ABI line, install, boot, reboot, its
 * work lock and its log level -- comes in through fcon_config_t.
 *
 * SPDX-License-Identifier: MIT
 */
#include "feckless_console.h"
#include "feckless_ymodem.h"

#include <dirent.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "esp_vfs_fat.h"
#include "hal/usb_serial_jtag_ll.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "sha256.h"

static const char *TAG = "console";

static fcon_config_t s_cfg;
static bool s_started;

/* One write a line (9031): a line made of a vprintf and a putchar could
 * be split by another task's printf between the two. */
void fcon_reply(const char *fmt, ...)
{
    char line[FCON_LINE_MAX + 128];
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(line, sizeof line - 1, fmt, ap);
    va_end(ap);
    if (n < 0) return;
    if ((size_t)n > sizeof line - 2) n = (int)(sizeof line - 2);
    line[n++] = '\n';
    fwrite(line, 1, (size_t)n, stdout);
    fflush(stdout);
}
#define reply fcon_reply

static void lock(void)   { if (s_cfg.lock) s_cfg.lock(); }
static void unlock(void) { if (s_cfg.unlock) s_cfg.unlock(); }

/* ---- the volumes (Avoidant's vol.c; fcon_path() is in paths.c) ---------- */

bool fcon_hold(const char *path, storage_id_t *id)
{
    *id = storage_of_path(path);
    storage_hold_brief(*id);    /* STORAGE_COUNT: takes nothing */
    return *id != STORAGE_COUNT && storage_present(*id);
}

void fcon_release(storage_id_t id)
{
    if (id != STORAGE_COUNT) storage_release_brief(id);
}

esp_err_t fcon_space(const char *path, uint64_t *total, uint64_t *free_bytes)
{
    storage_id_t id;
    esp_err_t e = ESP_ERR_INVALID_STATE;
    if (fcon_hold(path, &id)) e = esp_vfs_fat_info(storage_mount_path(id), total, free_bytes);
    fcon_release(id);
    return e;
}

/* ---- what is being written (Avoidant's xfer.c) -------------------------- */

static portMUX_TYPE s_xmux = portMUX_INITIALIZER_UNLOCKED;
static fcon_xfer_t s_x;
static uint32_t s_xgen;

void fcon_xfer_begin(const char *what, const char *where)
{
    fcon_xfer_t x = { .active = true };
    snprintf(x.what, sizeof x.what, "%s", what);
    snprintf(x.where, sizeof x.where, "%s", where);
    taskENTER_CRITICAL(&s_xmux);
    s_x = x;
    s_xgen++;
    taskEXIT_CRITICAL(&s_xmux);
}

void fcon_xfer_file(const char *name, uint64_t done, uint64_t total)
{
    char n[sizeof s_x.name];
    snprintf(n, sizeof n, "%s", name);
    taskENTER_CRITICAL(&s_xmux);
    memcpy(s_x.name, n, sizeof n);
    s_x.done = done;
    s_x.total = total;
    s_xgen++;
    taskEXIT_CRITICAL(&s_xmux);
}

void fcon_xfer_end(void)
{
    taskENTER_CRITICAL(&s_xmux);
    s_x.active = false;
    s_xgen++;
    taskEXIT_CRITICAL(&s_xmux);
}

uint32_t fcon_xfer_get(fcon_xfer_t *out)
{
    taskENTER_CRITICAL(&s_xmux);
    *out = s_x;
    uint32_t g = s_xgen;
    taskEXIT_CRITICAL(&s_xmux);
    return g;
}

/* ---- commands ------------------------------------------------------------ */

/* The volume's own root: /sd or /usb itself. */
static bool is_root(const char *path)
{
    storage_id_t id = storage_of_path(path);
    return id != STORAGE_COUNT && !strcmp(path, storage_mount_path(id));
}

/* mkdir -p for the directories above path (on a volume). */
static void make_parents(const char *path)
{
    char tmp[FCON_LINE_MAX];
    snprintf(tmp, sizeof tmp, "%s", path);
    char *p = strchr(tmp + 1, '/');        /* past /sd or /usb */
    for (p = p ? p + 1 : tmp + strlen(tmp); *p; p++) {
        if (*p != '/') continue;
        *p = '\0';
        mkdir(tmp, 0775);
        *p = '/';
    }
}

static void cmd_ls(const char *arg)
{
    if (!*arg || !strcmp(arg, "/")) {
        /* the volumes themselves */
        for (int i = 0; i < STORAGE_COUNT; i++)
            if (storage_present((storage_id_t)i)) reply("D %s", storage_mount_path((storage_id_t)i) + 1);
        reply("OK");
        return;
    }
    char path[FCON_LINE_MAX];
    if (!fcon_path(arg, path, sizeof path)) { reply("ERR bad path: start with /sd or /usb"); return; }
    storage_id_t id;
    if (!fcon_hold(path, &id)) { fcon_release(id); reply("ERR %s is not mounted", storage_label(id)); return; }
    DIR *d = opendir(path);
    if (!d) {
        reply("ERR cannot open %s", path);
    } else {
        struct dirent *e;
        while ((e = readdir(d)) != NULL) {
            char full[FCON_LINE_MAX + 260];
            snprintf(full, sizeof full, "%s/%s", path, e->d_name);
            struct stat st;
            if (e->d_type == DT_DIR) reply("D %s", e->d_name);
            else if (stat(full, &st) == 0) reply("F %lld %s", (long long)st.st_size, e->d_name);
            else reply("F ? %s", e->d_name);
        }
        closedir(d);
        reply("OK");
    }
    fcon_release(id);
}

/*
 * YMODEM, on the console's port. During a transfer the port is read
 * straight from the hardware FIFO, not through the driver.
 *
 * The driver's interrupt empties the 64-byte FIFO into its ring buffer
 * whatever happens, and when the ring buffer is full the bytes are
 * dropped (usb_serial_jtag.c: xRingbufferSendFromISR()'s result is not
 * looked at). By then USB has acknowledged them, so the host never slows
 * down. A YMODEM-G stream, which nothing paces, fills the ring buffer the
 * first time the card stalls on a write: Avoidant's 0009 on a Tab5 failed
 * at 9216 bytes, "bad block". Left in the FIFO instead, unread bytes make
 * the hardware NAK the host's next packet, and USB's own flow control
 * holds the sender until the card catches up.
 *
 * So rb turns the receive interrupt off, takes whatever the ring buffer
 * already holds, and reads the FIFO itself until the transfer ends.
 */
static uint8_t s_pend[512];     /* from the ring buffer, read first */
static size_t s_pend_n, s_pend_at;

static void raw_begin(void)
{
    usb_serial_jtag_ll_disable_intr_mask(USB_SERIAL_JTAG_INTR_SERIAL_OUT_RECV_PKT);
    vTaskDelay(pdMS_TO_TICKS(2));   /* an interrupt already under way finishes */
    s_pend_at = 0;
    s_pend_n = 0;
    int r;
    while (s_pend_n < sizeof s_pend &&
           (r = usb_serial_jtag_read_bytes(s_pend + s_pend_n, sizeof s_pend - s_pend_n, 0)) > 0)
        s_pend_n += (size_t)r;
}

static void raw_end(void)
{
    usb_serial_jtag_ll_clr_intsts_mask(USB_SERIAL_JTAG_INTR_SERIAL_OUT_RECV_PKT);
    usb_serial_jtag_ll_ena_intr_mask(USB_SERIAL_JTAG_INTR_SERIAL_OUT_RECV_PKT);
}

static size_t yrd(void *ctx, uint8_t *buf, size_t n, int ms)
{
    (void)ctx;
    if (s_pend_at < s_pend_n) {
        size_t k = s_pend_n - s_pend_at < n ? s_pend_n - s_pend_at : n;
        memcpy(buf, s_pend + s_pend_at, k);
        s_pend_at += k;
        return k;
    }
    int64_t end = esp_timer_get_time() + (int64_t)ms * 1000, idle = esp_timer_get_time();
    for (;;) {
        if (usb_serial_jtag_ll_rxfifo_data_available()) {
            int r = usb_serial_jtag_ll_read_rxfifo(buf, n);
            if (r > 0) return (size_t)r;
        }
        int64_t now = esp_timer_get_time();
        if (now >= end) return 0;
        /* spin briefly -- the next packet is usually microseconds away --
         * then give the CPU back a tick at a time */
        if (now - idle < 2000) esp_rom_delay_us(10);
        else vTaskDelay(1);
    }
}

static void yflush(void *ctx)
{
    uint8_t b[256];
    while (yrd(ctx, b, sizeof b, 50)) { }
}

static void ywr(void *ctx, const uint8_t *buf, size_t n)
{
    (void)ctx;
    usb_serial_jtag_write_bytes(buf, n, portMAX_DELAY);
}

static void yprog(void *ctx, const char *name, uint64_t done, uint64_t total)
{
    (void)ctx;
    fcon_xfer_file(name, done, total);
}

/* rb [-f] [-g] <dir>: receive a YMODEM batch into dir. -g asks for
 * YMODEM-G (streaming); -f replaces files that are there. */
static void cmd_rb(char *arg)
{
    bool force = false, stream = false;
    while (arg[0] == '-') {
        for (char *p = arg + 1; *p && *p != ' '; p++) {
            if (*p == 'f') force = true;
            else if (*p == 'g') stream = true;
            else { reply("ERR usage: rb [-f] [-g] <dir>"); return; }
        }
        while (*arg && *arg != ' ') arg++;
        while (*arg == ' ') arg++;
    }
    char dir[FCON_LINE_MAX];
    if (!*arg || !fcon_path(arg, dir, sizeof dir)) { reply("ERR bad path: /sd/... or /usb/..."); return; }
    storage_id_t id;
    if (!fcon_hold(dir, &id)) {
        fcon_release(id);
        reply("ERR %s is not mounted", storage_label(id));
        return;
    }
    char probe[FCON_LINE_MAX + 4];
    snprintf(probe, sizeof probe, "%s/x", dir);
    make_parents(probe);
    struct stat st;
    if (stat(dir, &st) != 0 || !S_ISDIR(st.st_mode)) {
        fcon_release(id);
        reply("ERR cannot make %s", dir);
        return;
    }

    /* Nothing else may reach the port until the transfer is over: a log
     * line is bytes the sender reads as protocol, and the 'C' in "CHG_EN"
     * is a request to start. Off before READY, not after (Avoidant's
     * order): a firmware that keeps its logs on (Errant's map, beside
     * this) could put one between READY and the first block. */
    esp_log_level_t was = esp_log_level_get("*");
    esp_log_level_set("*", ESP_LOG_NONE);
    reply("READY %s %s, start the YMODEM send", stream ? "ymodem-g" : "ymodem", dir);
    fcon_xfer_begin("Receiving", dir);
    raw_begin();
    const ymodem_io_t io = { .read = yrd, .flush_in = yflush, .write = ywr, .progress = yprog };
    ymodem_result_t res;
    bool ok = ymodem_receive(&io, dir, force, stream, &res);
    fcon_xfer_end();
    vTaskDelay(pdMS_TO_TICKS(200));     /* let a sender finish and stop listening */
    yflush(NULL);
    raw_end();
    fcon_release(id);
    printf("\r\n");
    if (ok) reply("OK %d files, %llu bytes", res.files, (unsigned long long)res.bytes);
    else reply("ERR %s (%d files completed)", res.msg, res.files);
    esp_log_level_set("*", was);
}

/* sha256 <path>: "OK <hex>", read back from the card or the drive. */
static void cmd_sha256(const char *arg)
{
    char path[FCON_LINE_MAX];
    if (!fcon_path(arg, path, sizeof path)) { reply("ERR bad path: /sd/... or /usb/..."); return; }
    storage_id_t id;
    if (!fcon_hold(path, &id)) { fcon_release(id); reply("ERR %s is not mounted", storage_label(id)); return; }
    FILE *f = fopen(path, "rb");
    if (!f) {
        reply("ERR cannot open %s", path);
    } else {
        static uint8_t buf[16 * 1024];
        fcon_sha256_t h;
        fcon_sha256_init(&h);
        size_t n;
        while ((n = fread(buf, 1, sizeof buf, f)) > 0) fcon_sha256_update(&h, buf, n);
        bool err = ferror(f);
        fclose(f);
        if (err) {
            reply("ERR read failed");
        } else {
            uint8_t d[32];
            char hex[65];
            fcon_sha256_final(&h, d);
            for (int i = 0; i < 32; i++) sprintf(hex + 2 * i, "%02x", d[i]);
            reply("OK %s", hex);
        }
    }
    fcon_release(id);
}

static void cmd_rm_mkdir(bool mk, const char *arg)
{
    char path[FCON_LINE_MAX];
    if (!fcon_path(arg, path, sizeof path) || is_root(path)) { reply("ERR bad path: /sd/... or /usb/..."); return; }
    storage_id_t id;
    if (!fcon_hold(path, &id)) {
        reply("ERR %s is not mounted", storage_label(id));
    } else if (mk) {
        char probe[FCON_LINE_MAX + 4];
        snprintf(probe, sizeof probe, "%s/x", path);
        make_parents(probe);
        struct stat st;
        if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) reply("OK");
        else reply("ERR mkdir: %s", strerror(errno));
    } else {
        struct stat st;
        int r = stat(path, &st) != 0 ? -1 : S_ISDIR(st.st_mode) ? rmdir(path) : unlink(path);
        if (r == 0) reply("OK");
        else reply("ERR rm: %s", strerror(errno));
    }
    fcon_release(id);
}

/* echo <text>: "ECHO <sha256 of text, hex>". For the host to check that
 * it, and nothing else on the computer, is reading this port: a second
 * program with the port open takes some of what the Tab5 sends, and a
 * reply with pieces missing will not match. A hash rather than the text
 * back, so it shows the Tab5 received all of it, not that a terminal
 * echoed it. */
static void cmd_echo(const char *arg)
{
    fcon_sha256_t h;
    uint8_t d[32];
    char hex[65];
    fcon_sha256_init(&h);
    fcon_sha256_update(&h, arg, strlen(arg));
    fcon_sha256_final(&h, d);
    for (int i = 0; i < 32; i++) sprintf(hex + 2 * i, "%02x", d[i]);
    reply("ECHO %s", hex);
}

/* vols: "VOL sd mounted total=<bytes> free=<bytes>" or "VOL usb absent"
 * for each, then OK. */
static void cmd_vols(void)
{
    for (int i = 0; i < STORAGE_COUNT; i++) {
        const char *name = storage_mount_path((storage_id_t)i);
        uint64_t total, free_bytes;
        if (fcon_space(name, &total, &free_bytes) == ESP_OK)
            reply("VOL %s mounted total=%llu free=%llu", name + 1,
                  (unsigned long long)total, (unsigned long long)free_bytes);
        else
            reply("VOL %s absent", name + 1);
    }
    reply("OK");
}

static void cmd_help(void)
{
    reply("version | whoami | echo <text> | help | vols | ls [dir] | df [vol] | rb [-f] [-g] <dir> | sha256 <path>");
    char line[256] = "rm <path> | mkdir <path>";
    for (size_t i = 0; i < s_cfg.n_cmds; i++) {
        const char *u = s_cfg.cmds[i].usage ? s_cfg.cmds[i].usage : s_cfg.cmds[i].name;
        size_t l = strlen(line);
        snprintf(line + l, sizeof line - l, " | %s", u);
    }
    reply("%s", line);
    reply("OK");
}

static void handle(char *line)
{
    char *arg = line;
    while (*arg && *arg != ' ') arg++;
    if (*arg) *arg++ = '\0';
    while (*arg == ' ') arg++;
    const char *cmd = line;

    if (!strcasecmp(cmd, "version")) {
        reply("%s", s_cfg.title ? s_cfg.title : "Tab5");
        for (size_t i = 0; i < s_cfg.n_version_lines; i++) reply("%s", s_cfg.version_lines[i]);
        reply("CONSOLE feckless %d", FCON_PROTOCOL);
        reply("OK");
        return;
    }
    if (!strcasecmp(cmd, "echo")) { cmd_echo(arg); return; }
    if (!strcasecmp(cmd, "whoami")) { reply("M5Stack Tab5"); reply("OK"); return; }
    if (!strcasecmp(cmd, "help")) { cmd_help(); return; }

    for (size_t i = 0; i < s_cfg.n_cmds; i++) {
        if (strcasecmp(cmd, s_cfg.cmds[i].name)) continue;
        if (s_cfg.cmds[i].volume) lock();
        s_cfg.cmds[i].run(arg);
        if (s_cfg.cmds[i].volume) unlock();
        return;
    }

    /* everything below touches a volume */
    lock();
    if (!strcasecmp(cmd, "ls")) {
        cmd_ls(arg);
    } else if (!strcasecmp(cmd, "df")) {
        uint64_t total, free_bytes;
        char path[FCON_LINE_MAX];
        if (!fcon_path(*arg ? arg : "/sd", path, sizeof path)) reply("ERR bad path: /sd or /usb");
        else if (fcon_space(path, &total, &free_bytes) == ESP_OK)
            reply("OK total=%llu free=%llu", (unsigned long long)total, (unsigned long long)free_bytes);
        else reply("ERR %s is not mounted", storage_label(storage_of_path(path)));
    } else if (!strcasecmp(cmd, "vols")) {
        cmd_vols();
    } else if (!strcasecmp(cmd, "rb")) {
        cmd_rb(arg);
    } else if (!strcasecmp(cmd, "sha256")) {
        cmd_sha256(arg);
    } else if (!strcasecmp(cmd, "rm") || !strcasecmp(cmd, "mkdir")) {
        cmd_rm_mkdir(!strcasecmp(cmd, "mkdir"), arg);
    } else {
        reply("ERR unknown command, type 'help' for command list");
    }
    unlock();
}

/*
 * "EVENT sd mounted", "EVENT usb removed": told to the host when a card
 * or a drive comes or goes, so a host does not have to ask. Only between
 * commands -- this runs in the console task, so never inside a reply, and
 * never during a YMODEM transfer, which would read it as protocol. The
 * first look reports what is already mounted.
 */
static void storage_events(void)
{
    static bool was[STORAGE_COUNT], looked;
    for (int i = 0; i < STORAGE_COUNT; i++) {
        bool now = storage_present((storage_id_t)i);
        if (looked ? now != was[i] : now)
            reply("EVENT %s %s", storage_mount_path((storage_id_t)i) + 1, now ? "mounted" : "removed");
        was[i] = now;
    }
    looked = true;
}

static void console_task(void *arg)
{
    (void)arg;
    static char line[FCON_LINE_MAX];
    size_t len = 0;
    bool overflow = false;
    for (;;) {
        uint8_t c;
        if (usb_serial_jtag_read_bytes(&c, 1, pdMS_TO_TICKS(250)) != 1) {
            storage_events();
            continue;
        }
        if (c == '\r') continue;
        if (c != '\n') {
            if (len < sizeof line - 1) line[len++] = (char)c;
            else overflow = true;
            continue;
        }
        line[len] = '\0';
        while (len && line[len - 1] == ' ') line[--len] = '\0';
        char *start = line;
        while (*start == ' ') start++;
        /* 9031: the logs are off while a command answers, so no log
         * line from another task -- an app beside this keeps logging --
         * lands inside a reply, nor a reply inside a log line; rb turns
         * them off for its transfer as it always did. Back as they were
         * after the last line. */
        esp_log_level_t was = esp_log_level_get("*");
        esp_log_level_set("*", ESP_LOG_NONE);
        if (overflow) reply("ERR line too long");
        else if (*start) handle(start);
        esp_log_level_set("*", was);
        len = 0;
        overflow = false;
    }
}

esp_err_t fcon_start(const fcon_config_t *cfg)
{
    if (s_started) return ESP_ERR_INVALID_STATE;
    s_cfg = *cfg;
    usb_serial_jtag_driver_config_t dc = USB_SERIAL_JTAG_DRIVER_CONFIG_DEFAULT();
    dc.rx_buffer_size = 4096;
    dc.tx_buffer_size = 4096;
    esp_err_t e = usb_serial_jtag_driver_install(&dc);
    if (e != ESP_OK) return e;
    /* printf and the logs through the driver too, so they do not fight
     * it for the port */
    usb_serial_jtag_vfs_use_driver();
    if (s_cfg.log_level >= 0) esp_log_level_set("*", (esp_log_level_t)s_cfg.log_level);
    ESP_LOGI(TAG, "ready");
    const UBaseType_t prio = s_cfg.priority > 0 ? (UBaseType_t)s_cfg.priority : 5;
    const BaseType_t core = s_cfg.core >= 0 ? s_cfg.core : tskNO_AFFINITY;
    if (xTaskCreatePinnedToCore(console_task, "console", 8192, NULL, prio, NULL, core) != pdPASS)
        return ESP_ERR_NO_MEM;
    s_started = true;
    return ESP_OK;
}
