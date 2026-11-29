/*
 * launchertest.c -- feckless_launcher_decide(), compiled from the header.
 * (u-feckless-0089, from defeatist's launcherpresencetest.c/8067.)
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>

#include "feckless_launcher.h"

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

int main(void)
{
    /* has_factory, running_is_factory, has_app2 */

    /* flashed on its own, Arduino-style table: app0, app1, no factory */
    CHECK(feckless_launcher_decide(false, false, false) == FECKLESS_LAUNCHER_NONE, "standalone");

    /* installed in app2 under Avoidant, or an OTA slot under M5Launcher */
    CHECK(feckless_launcher_decide(true, false, true)  == FECKLESS_LAUNCHER_SLOT, "in app2 under Avoidant");
    CHECK(feckless_launcher_decide(true, false, false) == FECKLESS_LAUNCHER_SLOT, "in an OTA slot under M5Launcher");

    /* an ELF Avoidant loaded: the running partition is Avoidant's own */
    CHECK(feckless_launcher_decide(true, true, true)   == FECKLESS_LAUNCHER_HOSTED, "an ELF under Avoidant");

    /* a firmware that is simply in a factory-only layout: nothing above it */
    CHECK(feckless_launcher_decide(true, true, false)  == FECKLESS_LAUNCHER_NONE, "alone in factory");

    /* no factory slot: whatever else is true, no launcher */
    CHECK(feckless_launcher_decide(false, true, true)  == FECKLESS_LAUNCHER_NONE, "no factory, running_is_factory set");
    CHECK(feckless_launcher_decide(false, false, true) == FECKLESS_LAUNCHER_NONE, "no factory, app2 present");

    printf("%d checks, %d failures\n", checks, failures);
    return failures != 0;
}
