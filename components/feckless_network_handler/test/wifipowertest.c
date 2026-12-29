/*
 * wifipowertest.c -- wifipower.h (9041): what a download, a station, an
 * idle player and a remote's press make of the radio.
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>

#include "wifipower.h"

static int checks, failures;

#define CHECK(cond, ...) do {                                   \
    checks++;                                                   \
    if (!(cond)) {                                              \
        failures++;                                             \
        printf("  FAIL %s:%d: ", __FILE__, __LINE__);           \
        printf(__VA_ARGS__);                                    \
        printf("\n");                                           \
    }                                                           \
} while (0)

/* `s` seconds of the same, a look a second: the mode, and how often it moved. */
static int s_moves;
static wifipower_mode_t run(wifipower_t *p, int s, uint32_t bytes, uint32_t frames)
{
    for (int i = 0; i < s; i++) {
        const wifipower_mode_t was = p->mode;
        if (wifipower_step(p, bytes, frames, 1000, false, false) != was) s_moves++;
    }
    return p->mode;
}

int main(void)
{
    wifipower_t p = { 0 };
    CHECK(run(&p, 1, 0, 0) == WIFIPOWER_NORMAL, "a new one is normal");
    CHECK(run(&p, 58, 0, 0) == WIFIPOWER_NORMAL, "59 s is not a minute");
    CHECK(run(&p, 1, 0, 0) == WIFIPOWER_QUIET, "a minute is");

    /* A keepalive and its answer, now and then, leave it be. */
    CHECK(run(&p, 1, 108, 2) == WIFIPOWER_QUIET, "a keepalive woke it");
    CHECK(run(&p, 1, 700, 4) == WIFIPOWER_NORMAL, "a remote's press did not");
    CHECK(run(&p, 59, 0, 0) == WIFIPOWER_NORMAL && run(&p, 1, 0, 0) == WIFIPOWER_QUIET, "a minute from the press");

    /* A download, from quiet, at once; gaps in it are not its end. */
    CHECK(run(&p, 1, 210000, 300) == WIFIPOWER_BUSY, "a download");
    s_moves = 0;
    for (int i = 0; i < 20; i++) {
        run(&p, 3, 210000, 300);
        run(&p, 4, 0, 0);               /* the card is slow */
    }
    CHECK(s_moves == 0 && p.mode == WIFIPOWER_BUSY, "its gaps moved it %d times", s_moves);
    CHECK(run(&p, 1, 0, 0) == WIFIPOWER_NORMAL, "5 s after its last");
    CHECK(run(&p, 54, 0, 0) == WIFIPOWER_NORMAL && run(&p, 1, 0, 0) == WIFIPOWER_QUIET, "and a minute after");

    /* Radio, 320 and 128 kbit/s: normal, for an hour, without a move. */
    p = (wifipower_t){ 0 };
    s_moves = 0;
    CHECK(run(&p, 1800, 42000, 45) == WIFIPOWER_NORMAL && run(&p, 1800, 17000, 18) == WIFIPOWER_NORMAL && !s_moves,
          "a station moved it %d times", s_moves);

    /* The rate is a rate, however long the look was, and none is no look. */
    p = (wifipower_t){ 0 };
    CHECK(wifipower_step(&p, 100000, 100, 5000, false, false) == WIFIPOWER_NORMAL, "20 KB/s");
    CHECK(wifipower_step(&p, 100000, 100, 1000, false, false) == WIFIPOWER_BUSY, "100 KB/s");
    CHECK(wifipower_step(&p, 0, 0, 0, false, false) == WIFIPOWER_BUSY, "no time");
    CHECK(wifipower_step(&p, 0, 0, 61000, false, false) == WIFIPOWER_QUIET, "a long look");
    p.still_ms = p.slow_ms = UINT32_MAX - 10;
    CHECK(wifipower_step(&p, 0, 0, 1000, false, false) == WIFIPOWER_QUIET && p.still_ms == UINT32_MAX, "after 49 days");

    /* A page served: never quiet, and out of it at once if it was. */
    CHECK(wifipower_step(&p, 0, 0, 1000, false, true) == WIFIPOWER_NORMAL, "quiet with a page to open");
    CHECK(wifipower_step(&p, 0, 0, 3600000, false, true) == WIFIPOWER_NORMAL, "nor after an hour");
    CHECK(wifipower_step(&p, 210000, 300, 1000, false, true) == WIFIPOWER_BUSY, "a download still is one");
    CHECK(run(&p, 60, 0, 0) == WIFIPOWER_QUIET, "stopped serving");
    /* An access point: awake, and back to what it was after. */
    CHECK(wifipower_step(&p, 0, 0, 1000, true, false) == WIFIPOWER_BUSY, "an AP asleep");
    CHECK(wifipower_step(&p, 0, 0, 0, true, false) == WIFIPOWER_BUSY, "an AP, no time");
    CHECK(wifipower_step(&p, 0, 0, 1000, false, false) == WIFIPOWER_QUIET, "after the AP");

    printf("wifipowertest: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
