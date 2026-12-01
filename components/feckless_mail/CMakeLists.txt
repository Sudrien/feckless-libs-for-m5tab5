# SPDX-License-Identifier: MIT
# feckless_mail (8016): the outgoing mail account in NVS, shared by a
# launcher and its apps (mailcfg), and a form to set it with gfx and
# feckless_keyboard (mailform). Plain code with no hardware or task of its
# own, so an app links it into its ELF (ELF_COMPONENTS): its NVS calls are
# the ABI's nvs section, its gfx calls the core list's.
#
# 9001: mailsend, SMTP over TLS or STARTTLS. Its sockets are lwIP's and its
# TLS Mbed TLS's, which the ABI does not export (mailsend.h): an ELF app
# that calls it fails the ABI check, one that does not never pulls the
# object in. mailsmtp.c is the conversation alone, host-tested.
idf_component_register(
    SRCS "src/mailcfg.c" "src/mailform.c" "src/mailsmtp.c" "src/mailsend.c"
    INCLUDE_DIRS "include"
    REQUIRES feckless_nvs_handler feckless_graphics_handler feckless_keyboard
    PRIV_REQUIRES lwip mbedtls esp_timer
)

# 9021: in an ELF built for a box, mailsend() is the launcher's
# (mailsend_box.h): src/mailsend_box.c in place of mailsend.c and
# mailsmtp.c, which need lwIP's sockets and Mbed TLS. feckless_abi_box_elf()
# marks such a build after this file has run (FECKLESS_BOX_ELF), so the
# sources are chosen at the end of the top-level CMakeLists.txt, as
# feckless_box_libc's are.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    function(_feckless_mail_in_box lib dir)
        get_property(_elf GLOBAL PROPERTY FECKLESS_BOX_ELF)
        if(NOT _elf)
            return()
        endif()
        set_property(TARGET ${lib} PROPERTY SOURCES
                     "${dir}/src/mailcfg.c" "${dir}/src/mailform.c" "${dir}/src/mailsend_box.c")
        message(STATUS "feckless_mail: a box's ELF, so mailsend() is the launcher's")
    endfunction()
    cmake_language(EVAL CODE "
        cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]]
            CALL _feckless_mail_in_box [[${COMPONENT_LIB}]] [[${CMAKE_CURRENT_LIST_DIR}]])")
endif()
