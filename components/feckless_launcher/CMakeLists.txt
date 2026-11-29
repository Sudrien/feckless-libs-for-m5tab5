# SPDX-License-Identifier: MIT
# feckless_launcher: is a launcher above this firmware, and the way back
# (u-feckless-0089).
#
# app_update (esp_ota_ops) and spi_flash (esp_partition) are PRIV: the
# header exposes none of their types. A boxed ELF that requires this
# component resolves the esp_ota/esp_partition calls in src/ against its
# own absent.c fakes at link time, as defeatist's launcher.c did before it
# moved here.
idf_component_register(
    SRCS "src/feckless_launcher.c"
    INCLUDE_DIRS "include"
    PRIV_REQUIRES app_update spi_flash esp_system
)
