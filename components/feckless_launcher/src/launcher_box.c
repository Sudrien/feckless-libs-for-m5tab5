/*
 * launcher_box.c -- feckless_launcher in an ELF built for a box (9023).
 *
 * A boxed app has no partition table of its own to read, and cannot pick
 * a boot slot or restart the board. So here:
 *
 *   - feckless_launcher_kind() and feckless_launcher_present() are not
 *     defined: they are imports, answered by the launcher that runs the
 *     box (feckless_box_calls' box_launcher.c) from its own table. Under
 *     Avoidant that is HOSTED; under an app's own .bin flashed alone it is
 *     NONE, and the app hides its exit; under an app's .bin installed in a
 *     launcher's slot it is SLOT.
 *   - feckless_launcher_exit() ends the app asking for the launcher
 *     (feckless_box_end_wish(FECKLESS_BOX_WISH_LAUNCHER), u-feckless-0087),
 *     after feckless_launcher_before_restart(). The launcher does the rest:
 *     Avoidant's menu comes back of itself; an app's own .bin calls the
 *     real feckless_launcher_exit() on its side, which picks the factory
 *     slot and restarts.
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdint.h>

#include "feckless_launcher.h"

#include "esp_system.h"   /* esp_restart: in a box, the app's end */

void feckless_box_end_wish(uint32_t wish);     /* the box section's */
#define BOX_WISH_LAUNCHER   (2)                /* feckless_box_calls.h's FECKLESS_BOX_WISH_LAUNCHER */

__attribute__((weak)) void feckless_launcher_before_restart(void) {}

void feckless_launcher_exit(void)
{
    if (!feckless_launcher_present()) return;  /* nothing above us */
    feckless_launcher_before_restart();
    feckless_box_end_wish(BOX_WISH_LAUNCHER);
    esp_restart();                             /* the box ends the app here */
}
