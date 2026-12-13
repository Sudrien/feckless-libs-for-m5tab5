/*
 * texttest.c -- feckless_netform's word table and netcheck (9035).
 *
 *   every English key the form draws (T("...") in netform.c) is a row;
 *   every row has all seven languages, non-empty, with the same printf
 *   conversions in the same order as its English;
 *   netform_set_language() picks by code, falls back to English;
 *   netcheck's verdicts and plans, as Defeatist's portalweb tests had them.
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "netcheck.h"
#include "netform.h"
#include "netform_text.h"

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* The conversions of a format, e.g. "%.32s%s", into out. */
static void convs(const char *s, char *out, size_t cap)
{
    size_t o = 0;
    for (; *s; s++) {
        if (*s != '%') continue;
        s++;
        if (*s == '%') continue;
        while (*s && !strchr("sdiuxXcp", *s)) { if (o + 1 < cap) out[o++] = *s; s++; }
        if (*s && o + 1 < cap) out[o++] = *s;
        if (o + 1 < cap) out[o++] = '|';
        if (!*s) break;
    }
    out[o] = 0;
}

static void keys_from_source(const char *path)
{
    FILE *fp = fopen(path, "rb");
    CHECK(fp != NULL, "open %s", path);
    if (!fp) return;
    static char src[1 << 16];
    const size_t n = fread(src, 1, sizeof src - 1, fp);
    fclose(fp);
    src[n] = 0;
    int found = 0;
    for (const char *p = src; (p = strstr(p, "T(\"")) != NULL; ) {
        p += 2;
        /* one or more adjacent literals, joined */
        char key[512];
        size_t k = 0;
        while (*p == '"') {
            p++;
            while (*p && *p != '"' && k + 1 < sizeof key) {
                if (*p == '\\' && p[1]) p++;
                key[k++] = *p++;
            }
            if (*p == '"') p++;
            while (*p == ' ' || *p == '\n') p++;
        }
        key[k] = 0;
        found++;
        int row = -1;
        for (int i = 0; i < netform_text_count; i++)
            if (strcmp(netform_text_rows[i].s[0], key) == 0) row = i;
        CHECK(row >= 0, "no row for \"%s\"", key);
    }
    CHECK(found >= 25, "only %d keys found in %s", found, path);
}

int main(int argc, char **argv)
{
    /* the table's own shape */
    for (int i = 0; i < netform_text_count; i++) {
        char en[64];
        convs(netform_text_rows[i].s[0], en, sizeof en);
        for (int l = 1; l < NETFORM_TEXT_LANGS; l++) {
            const char *t = netform_text_rows[i].s[l];
            CHECK(t && t[0], "%s: no %s", netform_text_rows[i].s[0], netform_text_langs[l]);
            if (!t) continue;
            char tr[64];
            convs(t, tr, sizeof tr);
            CHECK(strcmp(en, tr) == 0, "%s: \"%s\" vs %s \"%s\"", netform_text_rows[i].s[0], en,
                  netform_text_langs[l], tr);
        }
        for (int j = 0; j < i; j++)
            CHECK(strcmp(netform_text_rows[i].s[0], netform_text_rows[j].s[0]) != 0, "dup %s",
                  netform_text_rows[i].s[0]);
    }
    keys_from_source(argc > 1 ? argv[1] : "../src/netform.c");

    /* choosing */
    CHECK(strcmp(netform_text("Cancel"), "Cancel") == 0, "default en");
    netform_set_language("fr");
    CHECK(strcmp(netform_text("Wi-Fi is off."), "Le Wi-Fi est coupé.") == 0, "fr");
    netform_set_language("pt-BR");
    CHECK(strcmp(netform_text("Wi-Fi is off."), "O Wi-Fi está desligado.") == 0, "pt-BR as pt");
    netform_set_language("zh-CN");
    CHECK(strcmp(netform_text("Wi-Fi is off."), "Wi-Fi 已关闭。") == 0, "zh-CN");
    netform_set_language("zh-TW");
    CHECK(strcmp(netform_text("Cancel"), "Cancel") == 0, "zh-TW not zh-CN");
    netform_set_language("ja");
    CHECK(strcmp(netform_text("not a key"), "not a key") == 0, "unknown key");
    netform_set_language("french");
    CHECK(strcmp(netform_text("Cancel"), "Cancel") == 0, "\"french\" is not fr");
    netform_set_language(NULL);
    CHECK(strcmp(netform_text("Cancel"), "Cancel") == 0, "NULL");

    /* netcheck */
    char hex64[65];
    memset(hex64, 'a', 64); hex64[64] = 0;
    CHECK(netcheck("net", "password") == NETCHECK_OK_PASSPHRASE, "8");
    CHECK(netcheck("net", "1234567") == NETCHECK_BAD_SECRET, "7");
    CHECK(netcheck("net", hex64) == NETCHECK_OK_PSK, "64 hex");
    hex64[3] = 'g';
    CHECK(netcheck("net", hex64) == NETCHECK_BAD_SECRET, "64 not hex");
    CHECK(netcheck("", "password") == NETCHECK_BAD_SSID, "empty ssid");
    CHECK(netcheck("123456789012345678901234567890123", "password") == NETCHECK_BAD_SSID, "33");
    CHECK(netcheck("net", "") == NETCHECK_NO_SECRET, "open");
    CHECK(netcheck("net", "it\xe2\x80\x99s a pass") == NETCHECK_NON_ASCII, "curly");
    CHECK(netcheck("net", "tab\there!") == NETCHECK_BAD_SECRET, "control");
    CHECK(netcheck_net(3) == NETCHECK_NET_WPA2_ONLY, "wpa2");
    CHECK(netcheck_net(7) == NETCHECK_NET_WPA3_CAPABLE, "wpa2/3");
    CHECK(netcheck_net(0) == NETCHECK_NET_UNKNOWN, "open net");
    CHECK(netcheck_plan(NETCHECK_OK_PSK, NETCHECK_NET_WPA3_CAPABLE) == NETCHECK_TRY_AS_TYPED, "psk");
    CHECK(netcheck_plan(NETCHECK_OK_PASSPHRASE, NETCHECK_NET_WPA3_CAPABLE) == NETCHECK_TRY_PASSPHRASE_ONLY, "sae");
    CHECK(netcheck_plan(NETCHECK_OK_PASSPHRASE, NETCHECK_NET_UNKNOWN) == NETCHECK_TRY_PSK_THEN_PASSPHRASE, "unk");
    CHECK(netcheck_plan(NETCHECK_BAD_SSID, NETCHECK_NET_WPA2_ONLY) == NETCHECK_TRY_NONE, "bad");
    const uint8_t b[3] = { 0x00, 0xAB, 0x9f };
    char h[7];
    netcheck_hex(b, 3, h);
    CHECK(strcmp(h, "00ab9f") == 0, "hex %s", h);

    printf("texttest: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
