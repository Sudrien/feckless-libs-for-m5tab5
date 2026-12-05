# SPDX-License-Identifier: MIT
# feckless_console: line commands on the USB-C port, and files to the card
# by YMODEM (9030) -- Avoidant's console, for any firmware.
#
# console.c reads the USB-Serial/JTAG's FIFO directly during a transfer
# (its hal header is esp_hal_usb since IDF 6).
idf_component_register(
    SRCS "src/console.c" "src/paths.c" "src/ymodem.c" "src/sha256.c"
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "src"
    REQUIRES feckless_storage_handler log esp_common
    PRIV_REQUIRES esp_driver_usb_serial_jtag esp_hal_usb esp_timer fatfs vfs
)
