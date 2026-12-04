/* SPDX-License-Identifier: MIT */
#pragma once
#include <stdbool.h>
#include <stdint.h>

bool full_glyph(uint32_t cp, int *w, uint16_t rows[12]);
uint32_t full_count(void);
uint32_t full_cp(uint32_t i);      /* the i-th codepoint of the full table */

typedef struct { uint16_t cp; uint8_t w; uint16_t rows[12]; } full_ab_t;
extern const unsigned full_ab_count;
extern const full_ab_t full_ab_glyphs[];
