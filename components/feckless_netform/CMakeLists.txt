# SPDX-License-Identifier: MIT
# feckless_netform (9035): adding a Wi-Fi network on the device's own
# screen with feckless_keyboard -- Defeatist's netform, wifiadd and
# wifijoin, lifted. Plain code over gfx, the keyboard and the network
# handler's wifi.h and wifistore.h, so an app links it into its ELF
# (ELF_COMPONENTS): its radio calls are the ABI's network section.
idf_component_register(
    SRCS "src/netform.c" "src/netform_text.c" "src/netform_run.c"
         "src/netcheck.c" "src/wifijoin.c" "src/wifiadd.c"
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "src"
    REQUIRES feckless_graphics_handler feckless_keyboard feckless_network_handler
    PRIV_REQUIRES esp_wifi
)
