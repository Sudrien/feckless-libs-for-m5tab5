/*
 * feckless_launcher.c -- see feckless_launcher.h. The three table facts,
 * and the way back. (u-feckless-0089, from defeatist's launcher.c/8067.)
 *
 * esp_ota/esp_partition are PRIV: the header exposes only an enum and
 * plain types, so an app that includes it -- a boxed ELF, whose partition
 * table is faked for it by the app's own absent.c -- compiles against
 * nothing of theirs, and at link time absent.c's fakes answer the calls
 * below.
 *
 * SPDX-License-Identifier: MIT
 */
#include "feckless_launcher.h"

#include "esp_partition.h"
#include "esp_ota_ops.h"
#include "esp_system.h"   /* esp_restart */

static const esp_partition_t *launcher_factory(void)
{
    return esp_partition_find_first(ESP_PARTITION_TYPE_APP,
                                    ESP_PARTITION_SUBTYPE_APP_FACTORY, NULL);
}

static feckless_launcher_kind_t kind_of_table(void)
{
    const esp_partition_t *fac = launcher_factory();
    const bool has_app2 = esp_partition_find_first(ESP_PARTITION_TYPE_APP,
                                                   ESP_PARTITION_SUBTYPE_APP_OTA_0, "app2") != NULL;
    return feckless_launcher_decide(fac != NULL,
                                    fac && fac == esp_ota_get_running_partition(),
                                    has_app2);
}

feckless_launcher_kind_t feckless_launcher_kind(void)
{
    return kind_of_table();
}

bool feckless_launcher_present(void)
{
    return kind_of_table() != FECKLESS_LAUNCHER_NONE;
}

__attribute__((weak)) void feckless_launcher_before_restart(void) {}

void feckless_launcher_exit(void)
{
    switch (kind_of_table()) {
    case FECKLESS_LAUNCHER_SLOT:
        /* Choosing factory also erases otadata, which is how Avoidant
         * tells this from a reset out of its app2 (its 0015). */
        if (esp_ota_set_boot_partition(launcher_factory()) != ESP_OK) return;
        feckless_launcher_before_restart();
        esp_restart();                                /* does not return */
        break;
    case FECKLESS_LAUNCHER_HOSTED:
        /* The launcher's own slot is running, and nothing was chosen to
         * come back to: a restart lands in its menu. */
        feckless_launcher_before_restart();
        esp_restart();
        break;
    case FECKLESS_LAUNCHER_NONE:
    default:
        return;                                       /* nothing above us */
    }
}
