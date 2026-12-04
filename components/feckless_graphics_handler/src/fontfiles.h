/*
 * fontfiles.h -- gfx.c's side of the font files (9026): the glyphs
 * gfx_font_load() read from PSF2 files on the card, looked up by
 * codepoint. Private to this component; gfx.h has the public half.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The glyph for cp from the loaded files: 12 rows, bit 0 leftmost, as
 * ark12_glyph() gives them; *w its width, *adv how far the pen moves
 * (w + 1, or the file's own advance where the file has one, which is
 * Arabic's: it joins). False when no loaded file has cp, or none is
 * loaded; then nothing is written.
 */
bool fontfiles_glyph(uint32_t cp, int *w, int *adv, uint16_t rows[12]);

/* gfx.c drew cp as notdef: remembered for gfx_font_wanted() if a file
 * that is not loaded might have it. */
void fontfiles_missed(uint32_t cp);
