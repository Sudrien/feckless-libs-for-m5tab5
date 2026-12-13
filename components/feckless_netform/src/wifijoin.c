/*
 * wifijoin.c -- see wifijoin.h. Defeatist's, with netcheck's names.
 *
 * SPDX-License-Identifier: MIT
 */
#include "wifijoin.h"

#include <stdbool.h>
#include <string.h>

#include "esp_log.h"
#include "esp_wifi.h"           /* ESP_ERR_WIFI_PASSWORD */
#include "wifi.h"
#include "wifistore.h"

esp_err_t wifijoin_try(const char *TAG, const char *ssid, const char *pass, netcheck_net_t net)
{
    const netcheck_t kind = netcheck(ssid, pass);
    const netcheck_plan_t plan = netcheck_plan(kind, net);
    if (plan == NETCHECK_TRY_NONE) return ESP_ERR_INVALID_ARG;

    ESP_LOGI(TAG, "trying %.32s (%s)", ssid,
             plan == NETCHECK_TRY_AS_TYPED        ? "PSK as typed" :
             plan == NETCHECK_TRY_PASSPHRASE_ONLY ? "passphrase only: WPA3-capable network" :
             net  == NETCHECK_NET_WPA2_ONLY       ? "PSK, then passphrase: WPA2 network" :
                                                    "PSK, then passphrase: not in the scan");

    esp_err_t err = ESP_ERR_INVALID_ARG;
    const char *stored = NULL;
    bool is_psk = false;
    char hex[WIFISTORE_SECRET_MAX + 1] = { 0 };

    if (plan == NETCHECK_TRY_AS_TYPED) {
        err = wifi_join(ssid, pass, WIFI_JOIN_TIMEOUT_MS);
        stored = pass;
        is_psk = true;
    } else if (plan == NETCHECK_TRY_PSK_THEN_PASSPHRASE) {
        uint8_t key[32];
        /* PBKDF2-HMAC-SHA1, the SSID as salt, 4096 rounds: the handler's. */
        const esp_err_t rc = wifi_psk(ssid, pass, key);
        if (rc == ESP_OK) {
            netcheck_hex(key, sizeof(key), hex);
            err = wifi_join(ssid, hex, WIFI_JOIN_TIMEOUT_MS);
            stored = hex;
            is_psk = true;
        } else {
            ESP_LOGW(TAG, "PBKDF2 failed (%s); trying the passphrase", esp_err_to_name(rc));
            err = ESP_ERR_WIFI_PASSWORD;
        }
        memset(key, 0, sizeof(key));
        /* Refused, not absent: most likely an AP that insists on SAE,
         * which cannot use a precomputed key. */
        if (err == ESP_ERR_WIFI_PASSWORD) {
            err = wifi_join(ssid, pass, WIFI_JOIN_TIMEOUT_MS);
            stored = pass;
            is_psk = false;
        }
    } else if (plan == NETCHECK_TRY_PASSPHRASE_ONLY) {
        err = wifi_join(ssid, pass, WIFI_JOIN_TIMEOUT_MS);
        stored = pass;
        is_psk = false;
    }

    if (err == ESP_OK) {
        const esp_err_t saved = wifistore_save(ssid, stored, is_psk);
        if (saved != ESP_OK) {
            ESP_LOGE(TAG, "joined but could not save: %s", esp_err_to_name(saved));
            err = saved;
        } else {
            ESP_LOGI(TAG, "saved %.32s as %s", ssid, is_psk ? "PSK" : "passphrase");
        }
    }
    memset(hex, 0, sizeof(hex));
    return err;
}
