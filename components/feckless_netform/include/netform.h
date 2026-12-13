/*
 * netform.h -- adding a Wi-Fi network on the device's own screen, with
 * feckless_keyboard. 9035: Defeatist's netform (its u-defeatist-0048),
 * lifted so Spurious and the other apps type a network in rather than
 * borrowing a phone.
 *
 * Two pages:
 *
 *   LIST    the scan: one row a network, strongest first, a name once,
 *           hidden ones left out; open networks dimmed, because netcheck()
 *           refuses them ("Open networks are not supported yet."). Under
 *           it Cancel, Scan again, and Other network -- for a hidden one,
 *           typed by name.
 *   ENTER   the network's name (typed only for Other), the password with
 *           Show, a note, Back and Join, and the keyboard with a space bar.
 *
 * Two layers. The form itself (netform_fit ... netform_done) owns no
 * task, radio or hardware, so it runs on a host under ASan
 * (test/netformtest.c). The run helpers at the end (netform_open,
 * netform_poll, netform_touch) are the glue an app would otherwise copy:
 * they start scans and joins through wifiadd.h and feed the results back.
 *
 * Its words are its own table, in the seven languages the apps draw:
 * netform_set_language() picks one.
 *
 * State is held as values and enums and put into words at draw time. The
 * password lives in f->pass from the first key to a join that worked or
 * netform_done(), and nowhere else.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "feckless_keyboard.h"
#include "netcheck.h"
#include "wifi.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Networks listed: as many as Defeatist's portal kept. */
#define NETFORM_SEEN_MAX    (24)

typedef enum { NETFORM_LIST = 0, NETFORM_ENTER } netform_page_t;

/* What the app last told it, from wifiadd.h's jobs. */
typedef enum {
    NETFORM_IDLE = 0,
    NETFORM_SCANNING,
    NETFORM_JOINING,
    NETFORM_JOINED,         /* joined and saved */
    NETFORM_FAILED,         /* err says why */
} netform_status_t;

/* What a tap did. */
typedef enum {
    NETFORM_NONE = 0,       /* nothing: no need to redraw */
    NETFORM_REDRAW,
    NETFORM_CLOSE,          /* Cancel, or Done after a join: leave */
    NETFORM_SCAN,           /* Scan again: start a scan, then netform_set_scan() */
    NETFORM_JOIN,           /* Join, and the pair passed netcheck():
                             * hand f->ssid, f->pass and netcheck_net(f->auth)
                             * (UNKNOWN if !from_scan) to the join,
                             * then netform_set_status(JOINING) */
} netform_result_t;

/* Why Join was refused before trying, or none. */
typedef enum {
    NETFORM_NOTE_NONE = 0,
    NETFORM_NOTE_BAD_SSID,
    NETFORM_NOTE_OPEN,
    NETFORM_NOTE_BAD_SECRET,
    NETFORM_NOTE_NON_ASCII,
} netform_note_t;

typedef struct {
    /* where: the whole rectangle, which it fills */
    int x, y, w, h;
    int row_h;              /* a row, a button, a key */
    int scale;              /* gfx text scale */
    uint16_t bg, row, field, key, text, dim, edge, go, bad, on;

    /* set by netform_begin() and the calls below */
    netform_page_t page;
    netform_status_t status;
    esp_err_t err;          /* with NETFORM_FAILED */
    bool scan_failed;       /* the last scan came back -1 */
    bool scanned;           /* a scan has come back since netform_begin() */
    wifi_seen_t seen[NETFORM_SEEN_MAX];
    int seen_n;
    char ssid[33];
    char pass[65];          /* a passphrase or 64 hex digits, and its terminator */
    bool other;             /* the name is typed (Other network) */
    int focus;              /* 0 the name, 1 the password */
    bool reveal;
    uint8_t auth;           /* the scanned network's wifi_auth_mode_t ... */
    bool from_scan;         /* ... when it came from the list: netcheck_net() of it */
    netform_note_t note;
    bool open_tapped;       /* LIST: an open network was tapped; say why not */
    kbd_t kb;
} netform_t;

/* The geometry for a w x h screen at (x, y): a row a twelfth of the
 * height at most 72 px, the width at most 900 px and centred, so the
 * ENTER page -- the tallest -- fits portrait and landscape alike. The
 * colours are the caller's. */
void netform_fit(netform_t *f, int x, int y, int w, int h);

/* The height the ENTER page reaches from f->y, for the test. */
int netform_enter_h(const netform_t *f);

/* Start on LIST, scanning; set the geometry and colours first. The caller
 * starts the scan. */
void netform_begin(netform_t *f);

/* A scan's result: n networks in raw (wifi_scan_list()'s), or n < 0 for
 * a failed scan. Status back to IDLE. */
void netform_set_scan(netform_t *f, const wifi_seen_t *raw, int n);

/* The join's progress, or a scan's start. */
void netform_set_status(netform_t *f, netform_status_t status, esp_err_t err);

void netform_draw(const netform_t *f);
netform_result_t netform_tap(netform_t *f, int tx, int ty);

/* The password cleared: after a join has its copy, and on leaving. */
void netform_forget_pass(netform_t *f);
void netform_done(netform_t *f);

/* Rows the list page shows, for the test. */
int netform_list_rows(const netform_t *f);

/*
 * The language its words are drawn in: "en", "es", "fr", "it", "ja",
 * "pt", "zh-CN" (a region after the language is ignored but for zh).
 * Anything else, or NULL, draws English. Global: one screen, one language.
 */
void netform_set_language(const char *code);

/* ---- running it: the glue over wifiadd.h ---------------------------- */

/* Clear f, fit it to the rectangle, begin, and start a scan. Colours are
 * set after netform_fit's defaults by the caller through f before the
 * first draw, or passed in as the ten colours in `colours` (bg row field
 * key text dim edge go bad on), or NULL for the defaults. */
void netform_open(netform_t *f, int x, int y, int w, int h, const uint16_t colours[10]);

/* A finished scan or join into the form. true when it changed, to redraw.
 * Call from the task that draws, each loop. */
bool netform_poll(netform_t *f);

/* A tap: netform_tap(), with SCAN and JOIN started. Returns what
 * netform_tap() did; NETFORM_CLOSE means the form is done (netform_done()
 * has been called) and the app leaves it. */
netform_result_t netform_touch(netform_t *f, int tx, int ty);

#ifdef __cplusplus
}
#endif
