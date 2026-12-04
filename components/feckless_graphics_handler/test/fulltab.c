/*
 * fulltab.c -- for fonttest (9026): the full built-in tables, ark12's
 * and arabixel's, under other names, so one binary can hold them beside
 * fonts/ark12_min's and compare every glyph the files give back.
 *
 * SPDX-License-Identifier: MIT
 */
#include "fulltab.h"

#include <string.h>

#define ark12_runs     full_ark12_runs
#define ark12_flags    full_ark12_flags
#define ark12_ckpt     full_ark12_ckpt
#define ark12_litbase  full_ark12_litbase
#define ark12_lit      full_ark12_lit
#define ark12_tiles    full_ark12_tiles
#define ark12_tile_at  full_ark12_tile_at
#define ark12_tile_bits full_ark12_tile_bits
#define ark12_glyph    full_ark12_glyph
#include "../fonts/ark12/ark12.h"

bool full_glyph(uint32_t cp, int *w, uint16_t rows[12])
{
    return full_ark12_glyph(cp, w, rows);
}

uint32_t full_count(void) { return ARK12_COUNT; }

uint32_t full_cp(uint32_t i)
{
    for (int r = 0; r < ARK12_RUNS; r++) {
        const uint32_t n = full_ark12_runs[r].count & ~ARK12_RUN_FULL;
        if (i < n) return full_ark12_runs[r].first + i;
        i -= n;
    }
    return 0;
}
