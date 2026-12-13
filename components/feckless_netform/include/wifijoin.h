/*
 * wifijoin.h -- try a network and save it only if it worked. 9035.
 *
 * Defeatist's wifijoin.c (its portal.c's try_join(), 5122): netcheck's
 * plan, wifi_join() for each attempt, wifistore_save() of exactly what
 * joined. In a box, wifi_join, wifi_psk and wifistore_save are the
 * network section's (u-feckless-0083).
 *
 * Blocks for up to two join timeouts. Not from a UI task: wifiadd.h runs
 * it on one of its own. Never logs the secret, and clears its own copies.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include "esp_err.h"
#include "netcheck.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Check, plan, join, and on success save. `tag` names the caller in the
 * log lines.
 *
 *   ESP_OK                 joined and saved
 *   ESP_ERR_INVALID_ARG    the pair did not pass netcheck()
 *   anything else          wifi_join()'s or wifistore_save()'s error
 */
esp_err_t wifijoin_try(const char *tag, const char *ssid, const char *pass, netcheck_net_t net);

#ifdef __cplusplus
}
#endif
