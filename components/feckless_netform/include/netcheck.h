/*
 * netcheck.h -- whether a Wi-Fi name and password can be tried, and in
 * what order. 9035.
 *
 * Defeatist's portalweb.h's checks and join plan (its 5122 and the
 * measurements recorded there), renamed so an app with its own portalweb
 * links both. Pure: no radio, no task.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    NETCHECK_OK_PASSPHRASE = 0,     /* 8..63 printable ASCII             */
    NETCHECK_OK_PSK,                /* exactly 64 hex digits, as typed   */
    NETCHECK_BAD_SSID,              /* empty or longer than 32 bytes     */
    NETCHECK_NO_SECRET,             /* empty: open networks unsupported  */
    NETCHECK_BAD_SECRET,            /* wrong length or characters        */
    NETCHECK_NON_ASCII,             /* a byte >= 0x80: see below         */
} netcheck_t;

/*
 * Whether a pair can be tried at all, before the radio is touched. The
 * lengths are WPA's own: a passphrase is 8 to 63 printable ASCII
 * characters, and 64 characters can only be a hex PSK. Open networks are
 * refused: wifistore keeps a secret for every network and has nowhere to
 * put "none".
 *
 * A byte >= 0x80 is NETCHECK_NON_ASCII rather than a bad length: a phone
 * or a keyboard's "smart punctuation" turns ' into a curly apostrophe,
 * and "8 to 63 characters" would be a false explanation of that.
 */
netcheck_t netcheck(const char *ssid, const char *secret);

/* What a scanned network's security says about which key it can use. */
typedef enum {
    NETCHECK_NET_UNKNOWN = 0,       /* not in the scan, or an auth mode
                                       this does not reason about */
    NETCHECK_NET_WPA2_ONLY,         /* WPA, WPA2, WPA/WPA2 */
    NETCHECK_NET_WPA3_CAPABLE,      /* WPA3, WPA2/WPA3 */
} netcheck_net_t;

/* From a wifi_seen_t's auth (a wifi_auth_mode_t). */
netcheck_net_t netcheck_net(uint8_t auth);

/*
 * The order to try: a typed 64-hex PSK as it is; a passphrase on a
 * WPA3-capable network as it is (SAE cannot use a precomputed key);
 * otherwise the PSK derived from it first, which joins a WPA2 network
 * faster, then the passphrase if that was refused. Measured by Defeatist
 * on a WPA2-only guest network beside a WPA2/WPA3 one.
 */
typedef enum {
    NETCHECK_TRY_NONE = 0,              /* the pair did not check out */
    NETCHECK_TRY_AS_TYPED,              /* a 64-hex PSK: exactly that */
    NETCHECK_TRY_PSK_THEN_PASSPHRASE,   /* derive, try, fall back */
    NETCHECK_TRY_PASSPHRASE_ONLY,       /* WPA3-capable: skip the PSK */
} netcheck_plan_t;

netcheck_plan_t netcheck_plan(netcheck_t kind, netcheck_net_t net);

/* Lower-case hex of `n` bytes into `out`, which needs 2n + 1. */
void netcheck_hex(const uint8_t *in, size_t n, char *out);

#ifdef __cplusplus
}
#endif
