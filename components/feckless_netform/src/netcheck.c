/*
 * netcheck.c -- see netcheck.h. Defeatist's portalweb.c's, renamed.
 *
 * SPDX-License-Identifier: MIT
 */
#include "netcheck.h"

#include <string.h>

/* wifi_auth_mode_t's values, as ESP-IDF numbers them, so this needs no
 * esp_wifi.h and tests on a host. */
enum {
    AUTH_WPA_PSK = 2,
    AUTH_WPA2_PSK = 3,
    AUTH_WPA_WPA2_PSK = 4,
    AUTH_WPA3_PSK = 6,
    AUTH_WPA2_WPA3_PSK = 7,
};

static int hexval(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

netcheck_t netcheck(const char *ssid, const char *secret)
{
    const size_t sl = ssid ? strlen(ssid) : 0;
    if (sl == 0 || sl > 32) return NETCHECK_BAD_SSID;

    const size_t pl = secret ? strlen(secret) : 0;
    if (pl == 0) return NETCHECK_NO_SECRET;

    /* Before the length: UTF-8 changes the byte count, and a curly
     * quote in a 10-character password is not a length problem. */
    for (size_t i = 0; i < pl; i++) {
        if ((unsigned char)secret[i] >= 0x80) return NETCHECK_NON_ASCII;
    }

    if (pl == 64) {
        for (size_t i = 0; i < pl; i++) {
            if (hexval(secret[i]) < 0) return NETCHECK_BAD_SECRET;
        }
        return NETCHECK_OK_PSK;
    }
    if (pl < 8 || pl > 63) return NETCHECK_BAD_SECRET;
    for (size_t i = 0; i < pl; i++) {
        const unsigned char c = (unsigned char)secret[i];
        if (c < 0x20 || c > 0x7E) return NETCHECK_BAD_SECRET;
    }
    return NETCHECK_OK_PASSPHRASE;
}

netcheck_net_t netcheck_net(uint8_t auth)
{
    switch (auth) {
    case AUTH_WPA3_PSK:
    case AUTH_WPA2_WPA3_PSK:
        return NETCHECK_NET_WPA3_CAPABLE;
    case AUTH_WPA_PSK:
    case AUTH_WPA2_PSK:
    case AUTH_WPA_WPA2_PSK:
        return NETCHECK_NET_WPA2_ONLY;
    default:
        return NETCHECK_NET_UNKNOWN;
    }
}

netcheck_plan_t netcheck_plan(netcheck_t kind, netcheck_net_t net)
{
    switch (kind) {
    case NETCHECK_OK_PSK:
        /* Typed as a key. Even on a WPA3 network that is what was given,
         * and the refusal will say so. */
        return NETCHECK_TRY_AS_TYPED;
    case NETCHECK_OK_PASSPHRASE:
        return net == NETCHECK_NET_WPA3_CAPABLE ? NETCHECK_TRY_PASSPHRASE_ONLY
                                                : NETCHECK_TRY_PSK_THEN_PASSPHRASE;
    default:
        return NETCHECK_TRY_NONE;
    }
}

void netcheck_hex(const uint8_t *in, size_t n, char *out)
{
    static const char x[] = "0123456789abcdef";
    for (size_t i = 0; i < n; i++) {
        out[2 * i] = x[in[i] >> 4];
        out[2 * i + 1] = x[in[i] & 0xF];
    }
    out[2 * n] = '\0';
}
