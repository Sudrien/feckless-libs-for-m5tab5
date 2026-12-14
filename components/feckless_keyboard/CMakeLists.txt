# SPDX-License-Identifier: MIT
# feckless_keyboard (8010): an on-screen keyboard over gfx -- Spurious's,
# lifted; 8011: four staggered rows, shift and a symbol page. Plain code
# with no hardware of its own, so an app links it into its ELF
# (ELF_COMPONENTS) and its gfx calls are the ABI's.
idf_component_register(
    SRCS "src/feckless_keyboard.c" "src/kbd_cands.c"    # 9039: candidates
    INCLUDE_DIRS "include"
    REQUIRES feckless_graphics_handler
)

# 9039: KBD_IME_TAG is this component's release, where the conversion
# tables are assets beside the fonts (kbd_imefiles.h), as GFX_FONT_TAG is
# feckless_graphics_handler's.
file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/idf_component.yml" _kbd_v REGEX "^version:")
string(REGEX REPLACE "^version:[ \t]*\"?([^\" \t]*)\"?.*" "\\1" _kbd_v "${_kbd_v}")
target_compile_definitions(${COMPONENT_LIB} PUBLIC KBD_IME_TAG="v${_kbd_v}")
