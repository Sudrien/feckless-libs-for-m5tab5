/*
 * feckless_launcher.h -- is a launcher above this firmware, and the way
 * back to it. The shim side of an app's standalone .bin (and the launcher
 * itself) ask this; a boxed app reaches the same answer through the ABI
 * with its partition table faked for it.
 *
 * Both ways of being run by a launcher count (u-feckless-0089, from
 * defeatist's 8067): installed in a slot of the launcher's partition
 * table (a factory app exists and is not the one running -- Avoidant's
 * app2, M5Launcher's OTA slots), or an ELF the launcher loaded and runs
 * from its own slot (the table has Avoidant's "app2" beside it). Only a
 * firmware flashed on its own (the Arduino-style app0/app1 layout, no
 * factory) has none.
 *
 * feckless_launcher_decide() is the whole rule, from three facts about the
 * table, and is host-tested (test/). feckless_launcher_kind() gathers the
 * three from the partition table at run time.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FECKLESS_LAUNCHER_NONE = 0,   /* nothing to go back to */
    FECKLESS_LAUNCHER_SLOT,       /* we are in another slot: choose factory, then restart */
    FECKLESS_LAUNCHER_HOSTED,     /* we are the launcher's ELF: restart */
} feckless_launcher_kind_t;

/* The rule, from the three table facts. Pure; the one thing the host test
 * exercises. */
static inline feckless_launcher_kind_t
feckless_launcher_decide(bool has_factory, bool running_is_factory, bool has_app2)
{
    if (!has_factory) return FECKLESS_LAUNCHER_NONE;
    if (!running_is_factory) return FECKLESS_LAUNCHER_SLOT;
    return has_app2 ? FECKLESS_LAUNCHER_HOSTED : FECKLESS_LAUNCHER_NONE;
}

/* NONE / SLOT / HOSTED, from the partition table. Cheap, instant lookups:
 * safe from a draw path. */
feckless_launcher_kind_t feckless_launcher_kind(void);

/* feckless_launcher_kind() != FECKLESS_LAUNCHER_NONE. Used to hide the
 * exit affordance on a firmware flashed on its own, where there is nothing
 * to return to. */
bool feckless_launcher_present(void);

/*
 * Go back to the launcher. From another slot: choose the factory slot to
 * boot and restart. As the launcher's ELF: restart, which lands in its
 * menu. Does not return on success; a no-op (returns) when there is no
 * launcher. The caller stops playback/recording first; this does not
 * unmount or flush.
 */
void feckless_launcher_exit(void);

/*
 * Called just before the restart in feckless_launcher_exit(). Weak and
 * empty here (the trusted .bin has nothing to do). A boxed app overrides
 * it -- the app cannot restart the board, so its copy records that it
 * wants the launcher (feckless_box_end_wish) and the box ends.
 */
void feckless_launcher_before_restart(void);

#ifdef __cplusplus
}
#endif
