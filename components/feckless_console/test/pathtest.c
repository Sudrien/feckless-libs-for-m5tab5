/*
 * pathtest.c -- fcon_path(): what a path on the console may be (9030).
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <string.h>
#include "feckless_console.h"

static int checks, failures;
#define CHECK(c, ...) do { checks++; if (!(c)) { failures++; \
    printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

int main(void)
{
    static const struct { const char *in, *out; } ok[] = {
        { "/sd/maps", "/sd/maps" }, { "sd/maps", "/sd/maps" }, { "/sd", "/sd" },
        { "/sd/", "/sd" }, { "//usb/a/b/", "/usb/a/b" }, { "/sd/a..b", "/sd/a..b" },
        { "/sd/.hidden", "/sd/.hidden" },
    };
    static const char *const bad[] = {
        "/sdcard", "/tmp/x", "", "/", "/sd/../etc", "/sd/a/..", "..", "/usb/x/../../sd",
    };
    char out[64];
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; i++)
        CHECK(fcon_path(ok[i].in, out, sizeof out) && !strcmp(out, ok[i].out),
              "%s -> %s, not %s", ok[i].in, out, ok[i].out);
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++)
        CHECK(!fcon_path(bad[i], out, sizeof out), "%s accepted as %s", bad[i], out);
    char tiny[6];
    CHECK(!fcon_path("/sd/abcdef", tiny, sizeof tiny), "a path longer than the buffer is refused");
    printf("pathtest: %d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
