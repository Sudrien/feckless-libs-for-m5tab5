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

# 9023: in an ELF built for a box, the launcher's answer is the box's
# (src/launcher_box.c in place of src/feckless_launcher.c): no fakes of
# esp_ota/esp_partition needed in the app. feckless_abi_box_elf() marks
# such a build after this file has run (FECKLESS_BOX_ELF), so the source is
# chosen at the end of the top-level CMakeLists.txt, as feckless_mail's is.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    function(_feckless_launcher_in_box lib dir)
        get_property(_elf GLOBAL PROPERTY FECKLESS_BOX_ELF)
        if(NOT _elf)
            return()
        endif()
        set_property(TARGET ${lib} PROPERTY SOURCES "${dir}/src/launcher_box.c")
        message(STATUS "feckless_launcher: a box's ELF, so the launcher's answer is the box's")
    endfunction()
    cmake_language(EVAL CODE "
        cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]]
            CALL _feckless_launcher_in_box [[${COMPONENT_LIB}]] [[${CMAKE_CURRENT_LIST_DIR}]])")
endif()
