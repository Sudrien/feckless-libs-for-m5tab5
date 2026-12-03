/* SPDX-License-Identifier: MIT
 *
 * Is there a launcher above the app, for a boxed app (9023):
 * feckless_launcher_kind() and feckless_launcher_present(), answered from
 * the launcher's own partition table -- which a box cannot read -- so an
 * app shows its "Exit to launcher" only where there is one to go to.
 *
 * Where the launcher links feckless_launcher, its own answer: Avoidant
 * (factory running, app2 beside it) is HOSTED; an app's own .bin flashed
 * alone is NONE; one installed in a launcher's slot is SLOT. Where it does
 * not, HOSTED: whatever loaded the box is a launcher, and the app ending
 * brings it back. The way back itself is the app's end wish
 * (FECKLESS_BOX_WISH_LAUNCHER), which the launcher acts on.
 */
#include "box_calls_priv.h"

#if __has_include("feckless_launcher.h")
#include "feckless_launcher.h"
#define KIND()  ((uint32_t)feckless_launcher_kind())
#else
#define KIND()  (2u)                        /* FECKLESS_LAUNCHER_HOSTED */
#endif

H(c_feckless_launcher_kind)    { (void)w; (void)a; *ret = KIND(); return true; }
H(c_feckless_launcher_present) { (void)w; (void)a; *ret = KIND() != 0; return true; }

const feckless_umode_call_t box_launcher_calls[] = {
    FNU(feckless_launcher_kind), FNU(feckless_launcher_present),
};
const uint32_t box_launcher_calls_n = sizeof box_launcher_calls / sizeof box_launcher_calls[0];
