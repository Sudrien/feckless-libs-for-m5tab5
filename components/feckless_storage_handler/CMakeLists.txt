# feckless-libs-for-m5tab5: feckless_storage_handler
#
# usb_host_msc and fatfs are REQUIRED BY NAME and not listed in
# idf_component.yml: the player vendors both (usb_host_msc with fixes the
# registry does not have, fatfs patched for exFAT), and a project's own
# components/ wins over anything a manifest would pull. An application
# without its own copies adds espressif/usb_host_msc to its manifest; IDF
# carries fatfs. See README.md.
#
# SPDX-License-Identifier: MIT

idf_component_register(
    SRCS "src/storage.c" "src/storage_io.c" "src/storage_list.c" "src/storage_write.c"
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "private_include"
    REQUIRES esp_driver_i2c
    PRIV_REQUIRES esp_timer fatfs sdmmc esp_driver_sdmmc usb usb_host_msc
)

# 9034: IDF 6.1's SD host driver prints "src_freq_hz" at every host
# init -- once a second while the slot is empty, as the poll tries to
# mount. It is an ESP_EARLY_LOGI, and an early log has no tag filtering
# (esp_log_level.h), so esp_log_level_set("SD_HOST", ...) never reached it.
# Its component is compiled with its logs at WARN instead: that line is
# its only INFO, and its warnings and errors still show. IDF's own
# components come before this one, so its target exists here.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    idf_component_get_property(_sdmmc_lib esp_driver_sdmmc COMPONENT_LIB)
    if(TARGET ${_sdmmc_lib})
        target_compile_definitions(${_sdmmc_lib} PRIVATE LOG_LOCAL_LEVEL=ESP_LOG_WARN)
    else()
        message(WARNING "feckless_storage_handler: esp_driver_sdmmc's library is not "
                "made yet; its \"src_freq_hz\" line will print once a second with "
                "no card in")
    endif()
endif()

# 3004: usb_host_msc is required by name. The one beside this component
# in feckless-libs has the Tab5's fixes; say so when another is in use
# (the registry's, or a project's own copy), rather than fail -- it
# builds, it only does worse on the Tab5.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    idf_component_get_property(_msc_dir usb_host_msc COMPONENT_DIR)
    set(_msc_url "")
    if(EXISTS "${_msc_dir}/idf_component.yml")
        file(STRINGS "${_msc_dir}/idf_component.yml" _msc_url REGEX "^url:")
    endif()
    if(NOT _msc_url MATCHES "feckless-libs-for-m5tab5")
        message(WARNING "feckless_storage_handler: usb_host_msc is ${_msc_dir}, not "
                "feckless-libs' (components/usb_host_msc), which has the Tab5's "
                "DMA-sized transfers. Name that one in the project's manifest.")
    endif()
endif()
