/*
 * feckless_console.h -- line commands on the Tab5's USB-C port, and files
 * to the card by YMODEM (9030).
 *
 * Avoidant's console, moved here so any firmware can take files over the
 * cable: Avoidant itself, and an app's own .bin that runs it in a box
 * (Errant Moving Map's, beside the map). One command per line; every
 * reply ends with a line starting "OK" or "ERR".
 *
 *   version                 the firmware's title (fcon_config_t.title),
 *                           then any version_lines, then
 *                           "CONSOLE feckless <FCON_PROTOCOL>", then OK
 *   whoami                  "M5Stack Tab5", then OK
 *   echo <text>             "ECHO <sha256 of text, 64 hex digits>": the
 *                           host checks nothing else on the computer is
 *                           reading the port (it would take pieces)
 *   help                    the command list, then OK
 *   vols                    "VOL sd mounted total=<bytes> free=<bytes>" or
 *                           "VOL usb absent", one line each, then OK
 *   ls [dir]                "D <name>" or "F <size> <name>" a line, then
 *                           OK. With no dir, the volumes: "D sd", "D usb".
 *   df [vol]                "OK total=<bytes> free=<bytes>", of /sd
 *                           unless /usb is named
 *   rb [-f] [-g] <dir>      make dir, reply "READY ymodem[-g] <dir>, ...",
 *                           then receive a YMODEM batch into it
 *                           (feckless_ymodem.h): -g asks for YMODEM-G,
 *                           -f replaces files that are there. Ends "OK
 *                           <files> files, <bytes> bytes" or "ERR <why>
 *                           (<n> files completed)". Logs are off from
 *                           before READY until it ends.
 *   sha256 <path>           "OK <64 hex digits>", the file as read back
 *   rm <path>               a file or an empty directory
 *   mkdir <path>            a directory, and its parents
 *   + the firmware's own commands (fcon_config_t.cmds): Avoidant's
 *     install, boot and reboot
 *
 * Unasked, between commands: "EVENT sd mounted", "EVENT usb removed",
 * when a card or a drive comes or goes. Never inside a reply or a
 * transfer.
 *
 * Paths start with the volume: /sd/... for the card, /usb/... for a USB
 * drive (the leading slash may be left off); ".." is refused.
 *
 * The port is shared with the logs, which go through the same driver
 * (the console installs it): a host skips lines it does not expect. The
 * logs are off while a command answers (9031), so a log line never lands
 * inside a reply; between commands they go on as the firmware set them.
 * A firmware that wants a quieter port sets log_level.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"
#include "esp_log.h"
#include "storage.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The protocol, in "CONSOLE feckless <n>": 1 is the command set above,
 * Avoidant's before 9030 less install, boot and reboot. A host that sees
 * it knows rb, sha256, vols, ls, df, rm and mkdir are there whatever the
 * title says. */
#define FCON_PROTOCOL  1

/* The longest command line, and so the longest path. */
#define FCON_LINE_MAX  1024

/* A firmware's own command: `name` and the rest of the line in `arg`
 * (spaces at either end trimmed). It answers with fcon_reply(), ending
 * with an "OK" or "ERR" line. */
typedef struct {
    const char *name;
    const char *usage;              /* for help: "install <path>" */
    bool        volume;             /* run under lock()/unlock(), as the
                                     * file commands are */
    void      (*run)(char *arg);
} fcon_cmd_t;

typedef struct {
    /* "Avoidant v1.2.3": the first line of the answer to version. */
    const char        *title;
    /* More lines after it, or NULL: Avoidant's "ABI feckless v1". */
    const char *const *version_lines;
    size_t             n_version_lines;

    const fcon_cmd_t  *cmds;        /* the firmware's own, or NULL */
    size_t             n_cmds;

    /* Around every command that touches a volume, so it does not run
     * while the firmware is busy with the card itself (Avoidant's
     * work_lock). NULL: no lock. */
    void             (*lock)(void);
    void             (*unlock)(void);

    /* The log level from the start on: ESP_LOG_WARN keeps the port
     * mostly to the console, as Avoidant has it. Below 0 (FCON_LOG_KEEP):
     * left as it is, for a firmware whose logs are worth reading on the
     * port while the console waits. */
    int                log_level;

    int                core;        /* the task's: 0 or 1, or tskNO_AFFINITY (below 0) */
    int                priority;    /* 0: 5, Avoidant's */
} fcon_config_t;

#define FCON_LOG_KEEP  (-1)

/* Installs the USB-Serial/JTAG driver, routes printf and the logs
 * through it, and starts the console task. cfg is copied; the strings and
 * tables it points to must last. Once only. */
esp_err_t fcon_start(const fcon_config_t *cfg);

/* A reply line (no newline needed), from a firmware command. */
void fcon_reply(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

/* ---- what is being written, for a firmware's screen ---- */

typedef struct {
    bool     active;
    char     what[24];      /* "Receiving", or a firmware's own ("Installing") */
    char     where[64];     /* the directory, or the file */
    char     name[128];     /* the file now */
    uint64_t done, total;   /* total 0: not known */
} fcon_xfer_t;

/* A copy of the state, and a counter that moves whenever it changes. */
uint32_t fcon_xfer_get(fcon_xfer_t *out);
/* For a firmware command that writes, so its screen shows it the same way. */
void fcon_xfer_begin(const char *what, const char *where);
void fcon_xfer_file(const char *name, uint64_t done, uint64_t total);
void fcon_xfer_end(void);

/* ---- paths on the two volumes, as the console takes them ---- */

/* "/sd/bins/a.bin", "sd/bins/a.bin" or "/usb" -> "/sd/bins/a.bin" (no
 * trailing slash). False for anything not on /sd or /usb, or with a ".."
 * component. */
bool fcon_path(const char *in, char *out, size_t out_len);

/* Hold the volume path is on and say whether it is mounted. Always
 * paired with fcon_release(), mounted or not. */
bool fcon_hold(const char *path, storage_id_t *id);
void fcon_release(storage_id_t id);

/* Bytes on the volume path is on, and bytes free. */
esp_err_t fcon_space(const char *path, uint64_t *total, uint64_t *free_bytes);

#ifdef __cplusplus
}
#endif
