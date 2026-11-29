# SPDX-License-Identifier: MIT
# feckless_shim_import: import of saved Wi-Fi networks from an alternate
# launcher's config.conf, on the shim side of an app's standalone .bin
# (u-feckless-0089). Shim-only: a boxed app never links this -- it reads
# flash, decrypts and writes the credential store directly.
#
# feckless_launcher    -- is an alternate launcher in use (SLOT)
# feckless_network_handler -- wifistore_save/wifistore_count
# feckless_storage_handler -- STORAGE_SD_MOUNT (the card is mounted already)
# feckless_nvs_handler -- nvsh_get_u8/nvsh_set_u8 (the tried-once marker)
# app_update, spi_flash -- esp_ota_ops, esp_partition (scan the image)
# cjson                -- config.conf is JSON
idf_component_register(
    SRCS "src/feckless_shim_import.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES feckless_launcher feckless_network_handler
                  feckless_storage_handler feckless_nvs_handler
                  app_update spi_flash cjson
)
