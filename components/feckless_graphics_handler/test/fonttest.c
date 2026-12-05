/*
 * fonttest.c -- CONFIG_FECKLESS_GFX_FONT_FILES (9026), on the host.
 *
 * gfx.c and fontfiles.c built as a launcher with the option builds them,
 * with fonts/ark12_min and the empty arabixel, then:
 *
 *  - before a load: a Latin title draws without asking for anything, a
 *    kanji draws as notdef and gfx_font_wanted() names it;
 *  - gfx_font_load() of fonts/psf: every file loads, and every glyph the
 *    full built-in tables have -- all of ark12, all 226 of arabixel --
 *    comes back from the files with the same width and advance, and the
 *    same rows but for the Hangul Compatibility Jamo, which Fusion Pixel
 *    draws from Ark and ark12 from Galmuri; and wanted() is clear;
 *  - a missing file and a damaged one: the rest still load, and the
 *    return says which kind of trouble it was.
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shim.h"
#include "gfx.h"
#include "gfx_fontfiles.h"
#include "../src/fontfiles.h"
#include "fulltab.h"

static int failures, checks;

#define CHECK(cond, ...) do {                         \
    checks++;                                         \
    if (!(cond)) {                                    \
        failures++;                                   \
        printf("  FAIL %s:%d: ", __FILE__, __LINE__); \
        printf(__VA_ARGS__);                          \
        printf("\n");                                 \
    }                                                 \
} while (0)

#define PSF "../fonts/psf"

static void copy_file(const char *from, const char *to, long flip_at)
{
    FILE *a = fopen(from, "rb"), *b = fopen(to, "wb");
    if (!a || !b) { printf("cannot copy %s\n", from); exit(1); }
    int c;
    long i = 0;
    while ((c = fgetc(a)) != EOF) fputc(i++ == flip_at ? (c ^ 0xFF) : c, b);
    fclose(a);
    fclose(b);
}

static void test_before_load(void)
{
    CHECK(gfx_font_loaded() == 0, "loaded before a load");
    gfx_draw_text(10, 10, "Gymnop\xc3\xa9" "die No. 1 \xe2\x80\x94 \xe2\x85\x94", 3, 700, 0xFFFF);
    CHECK(gfx_font_wanted() == 0, "Latin asked for fonts: U+%04X", (unsigned)gfx_font_wanted());
    gfx_draw_text(10, 60, "Satie \xe4\xb8\xad\xe6\x96\x87", 3, 700, 0xFFFF);   /* 中文 */
    CHECK(gfx_font_wanted() == 0x4E2D, "wanted U+%04X, not U+4E2D", (unsigned)gfx_font_wanted());
    gfx_draw_text(10, 110, "\xe6\x96\x87", 3, 700, 0xFFFF);
    CHECK(gfx_font_wanted() == 0x4E2D, "wanted moved on to U+%04X", (unsigned)gfx_font_wanted());
    gfx_font_wanted_clear();
    CHECK(gfx_font_wanted() == 0, "clear did not clear");
}

static void test_every_glyph(void)
{
    const esp_err_t e = gfx_font_load(PSF);
    CHECK(e == ESP_OK, "load of %s: 0x%x", PSF, (unsigned)e);
    CHECK(gfx_font_loaded() == (1u << GFX_FONT_FILES) - 1u, "loaded mask 0x%x",
          (unsigned)gfx_font_loaded());

    int bad = 0;
    const uint32_t n = full_count();
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t cp = full_cp(i);
        uint16_t want[12], got[12];
        int ww = 0, gw = 0, ga = 0;
        if (!full_glyph(cp, &ww, want)) { bad++; continue; }
        const bool jamo = cp >= 0x3130 && cp <= 0x318F;
        if (!fontfiles_glyph(cp, &gw, &ga, got) || gw != ww || ga != ww + 1
            || (!jamo && memcmp(want, got, sizeof want))) {
            if (bad++ < 5) printf("  U+%04X: files differ from ark12\n", (unsigned)cp);
        }
    }
    CHECK(bad == 0, "%d of %u ark12 glyphs differ", bad, (unsigned)n);

    bad = 0;
    for (unsigned i = 0; i < full_ab_count; i++) {
        const full_ab_t *a = &full_ab_glyphs[i];
        uint16_t got[12];
        int gw = 0, ga = 0;
        if (!fontfiles_glyph(a->cp, &gw, &ga, got) || gw != a->w || ga != a->w
            || memcmp(a->rows, got, sizeof got)) {
            if (bad++ < 5) printf("  U+%04X: files differ from arabixel\n", a->cp);
        }
    }
    CHECK(bad == 0, "%d of %u arabixel glyphs differ", bad, full_ab_count);

    gfx_draw_text(10, 10, "\xe4\xb8\xad\xe6\x96\x87 \xed\x95\x9c", 3, 700, 0xFFFF);   /* 中文 한 */
    CHECK(gfx_font_wanted() == 0, "wanted U+%04X with everything loaded",
          (unsigned)gfx_font_wanted());
    gfx_draw_text(10, 10, "\xf0\x9f\x8e\xb5", 3, 700, 0xFFFF);   /* U+1F3B5, in no file */
    CHECK(gfx_font_wanted() == 0, "asked for a download that cannot help");
}

static void test_partial(void)
{
    /* Arabixel missing, Fusion's halfwidth damaged in its header. */
    const char *dir = "fonttest.tmp";
    char cmd[64], from[160], to[160];
    snprintf(cmd, sizeof cmd, "rm -rf %s && mkdir %s", dir, dir);
    if (system(cmd) != 0) { printf("mkdir failed\n"); exit(1); }
    for (int i = 0; i < GFX_FONT_FILES; i++) {
        const char *nm = gfx_font_files[i].name;
        if (!strcmp(nm, "arabixel.psfu")) continue;
        snprintf(from, sizeof from, PSF "/%s", nm);
        snprintf(to, sizeof to, "%s/%s", dir, nm);
        copy_file(from, to, !strcmp(nm, "fusion12-half.psfu") ? 28 : -1);  /* its width */
    }
    const esp_err_t e = gfx_font_load(dir);
    CHECK(e == ESP_ERR_INVALID_RESPONSE, "damaged file: 0x%x", (unsigned)e);
    const uint32_t m = gfx_font_loaded();
    CHECK(m == 0x0Eu, "loaded mask 0x%x", (unsigned)m);
    uint16_t rows[12];
    int w, a;
    CHECK(fontfiles_glyph(0x4E2D, &w, &a, rows) && w == 12, "no U+4E2D from fusion12-full");
    CHECK(fontfiles_glyph(0xD55C, &w, &a, rows) && w == 12, "no U+D55C from fusion12-full");
    CHECK(!fontfiles_glyph(0xFE8D, &w, &a, rows), "U+FE8D without its file");
    gfx_draw_text(10, 10, "\xef\xba\x8d", 3, 700, 0xFFFF);   /* U+FE8D, isolated alef */
    CHECK(gfx_font_wanted() == 0xFE8D, "wanted U+%04X, not U+FE8D", (unsigned)gfx_font_wanted());

    snprintf(cmd, sizeof cmd, "rm -rf %s", dir);
    if (system(cmd) != 0) printf("rm failed\n");

    CHECK(gfx_font_load("/nonexistent") == ESP_ERR_NOT_FOUND, "an empty directory");
    CHECK(gfx_font_loaded() == 0, "the old set survived an empty load");
}

int main(void)
{
    if (gfx_init(NULL, 720, 1280) != ESP_OK) { printf("gfx_init failed\n"); return 1; }
    test_before_load();
    test_every_glyph();
    test_partial();
    printf("fonttest: %d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}
