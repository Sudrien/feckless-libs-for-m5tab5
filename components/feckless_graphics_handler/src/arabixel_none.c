/*
 * arabixel_none.c -- arabixel's table, empty, for
 * CONFIG_FECKLESS_GFX_FONT_FILES (9026): Arabic is drawn from
 * arabixel.psfu on the card instead (fontfiles.c). The names stay
 * because exports.txt has them; arabixel_find() answers NULL, and
 * arabixel_shape() needs no glyphs.
 *
 * SPDX-License-Identifier: MIT
 */
#include "arabixel.h"

const unsigned arabixel_count = 0;
const arabixel_glyph_t arabixel_glyphs[1];
