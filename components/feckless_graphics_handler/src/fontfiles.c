/*
 * fontfiles.c -- the fonts from the SD card (9026).
 *
 * With CONFIG_FECKLESS_GFX_FONT_FILES the firmware carries only
 * fonts/ark12_min, Latin and the player's own symbols; the rest of what
 * ark12 and arabixel drew is in PSF2 files (fonts/psf, tools/gen_psfu.py)
 * that an app puts on the card and hands to gfx_font_load(). Each file
 * is read whole into PSRAM -- under 1 MB the lot -- and one sorted index
 * of every codepoint in them is built beside it, so a lookup is one
 * binary search and then the glyph's bytes where the file had them.
 *
 * Without the option every function here is a stub: gfx_font_load()
 * says ESP_ERR_NOT_SUPPORTED, and the built-in tables draw everything as
 * before. They exist either way because exports.txt names them.
 *
 * Locking: a lookup copies the glyph out under s_lock, and a load builds
 * the new set with no lock held, swaps it in under s_lock and frees the
 * old one after -- so a load never waits on drawing, or drawing on the
 * card, longer than a pointer swap.
 *
 * SPDX-License-Identifier: MIT
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_log.h"

#include "gfx.h"
#include "gfx_fontfiles.h"
#include "fontfiles.h"

#if CONFIG_FECKLESS_GFX_FONT_FILES

static const char *TAG = "fontfiles";

#define PSF2_MAGIC    0x864AB572u
#define PSF2_UNICODE  0x01u
#define GLYPH_H       12

typedef struct {
    uint8_t *buf;           /* the whole file */
    const uint8_t *bits;    /* buf + headersize */
    const uint8_t *adv;     /* "FKAD" advances, or NULL */
    uint32_t n, charsize, width;
} ffile_t;

typedef struct {
    uint32_t cp;
    uint16_t idx;
    uint8_t file;
    uint8_t pad;
} fentry_t;

typedef struct {
    ffile_t f[GFX_FONT_FILES];
    fentry_t *ent;
    uint32_t nent;
    uint32_t loaded;        /* bit i: gfx_font_files[i] */
} fset_t;

static SemaphoreHandle_t s_lock;
static fset_t *s_set;
static volatile uint32_t s_wanted;

static void lock_once(void)
{
    /* gfx_font_load() is the first caller that can race anything, and it
     * runs before the files exist to draw from; a lookup with no lock yet
     * has no set to read either. */
    if (!s_lock) s_lock = xSemaphoreCreateMutex();
}

static uint32_t rd32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* One UTF-8 codepoint of the Unicode table, or 0xFFFFFFFF; *p moved on. */
static uint32_t utf8_at(const uint8_t **p, const uint8_t *end)
{
    const uint8_t *s = *p;
    if (s >= end) return 0xFFFFFFFFu;
    const uint8_t b = *s;
    int n;
    uint32_t cp;
    if (b < 0x80)                 { *p = s + 1; return b; }
    else if ((b & 0xE0) == 0xC0)  { n = 1; cp = b & 0x1F; }
    else if ((b & 0xF0) == 0xE0)  { n = 2; cp = b & 0x0F; }
    else if ((b & 0xF8) == 0xF0)  { n = 3; cp = b & 0x07; }
    else return 0xFFFFFFFFu;
    if (end - s < n + 1) return 0xFFFFFFFFu;
    for (int i = 1; i <= n; i++) {
        if ((s[i] & 0xC0) != 0x80) return 0xFFFFFFFFu;
        cp = (cp << 6) | (s[i] & 0x3F);
    }
    *p = s + n + 1;
    return cp;
}

static void *read_file(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    void *buf = NULL;
    if (fseek(f, 0, SEEK_END) == 0) {
        const long n = ftell(f);
        if (n > 32 && n < 4 * 1024 * 1024 && fseek(f, 0, SEEK_SET) == 0) {
            buf = heap_caps_malloc((size_t)n, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
            if (buf && fread(buf, 1, (size_t)n, f) != (size_t)n) {
                heap_caps_free(buf);
                buf = NULL;
            }
            *len = (size_t)n;
        }
    }
    fclose(f);
    return buf;
}

/*
 * Checks a file as PSF2 with a Unicode table, 12 rows and the width
 * gfx_fontfiles.h expects of it (6 for a -half file, 12 otherwise), and
 * appends its codepoints to ent. A malformed file is refused whole.
 */
static bool parse(ffile_t *ff, size_t len, int fi, fentry_t *ent, uint32_t *nent, uint32_t cap)
{
    const uint8_t *b = ff->buf;
    const uint32_t magic = rd32(b), ver = rd32(b + 4), hs = rd32(b + 8), flags = rd32(b + 12);
    const uint32_t n = rd32(b + 16), cs = rd32(b + 20), h = rd32(b + 24), w = rd32(b + 28);
    const uint32_t want_w = strstr(gfx_font_files[fi].name, "-half") ? 6u : 12u;
    if (magic != PSF2_MAGIC || ver != 0 || !(flags & PSF2_UNICODE) || h != GLYPH_H
        || w != want_w || cs != GLYPH_H * ((w + 7) / 8) || hs < 32 || n == 0 || n > 0xFFFF
        || hs > len || (uint64_t)n * cs > len - hs) {
        ESP_LOGW(TAG, "%s: not a %ux12 PSF2 font with a Unicode table", gfx_font_files[fi].name,
                 (unsigned)want_w);
        return false;
    }
    ff->bits = b + hs;
    ff->n = n;
    ff->charsize = cs;
    ff->width = w;
    ff->adv = NULL;
    if (hs >= 40 && !memcmp(b + 32, "FKAD", 4)) {
        if (rd32(b + 36) != n || hs < 40 + n) {
            ESP_LOGW(TAG, "%s: its advances are not one a glyph", gfx_font_files[fi].name);
            return false;
        }
        ff->adv = b + 40;
    }
    /* The Unicode table: per glyph, codepoints, then 0xFE and sequences
     * (skipped: nothing here draws one glyph for several codepoints),
     * then 0xFF. */
    const uint8_t *p = ff->bits + (size_t)n * cs, *end = b + len;
    for (uint32_t g = 0; g < n; g++) {
        bool seq = false;
        for (;;) {
            if (p >= end) {
                ESP_LOGW(TAG, "%s: Unicode table ends at glyph %u of %u", gfx_font_files[fi].name,
                         (unsigned)g, (unsigned)n);
                return false;
            }
            if (*p == 0xFF) { p++; break; }
            if (*p == 0xFE) { seq = true; p++; continue; }
            const uint32_t cp = utf8_at(&p, end);
            if (cp == 0xFFFFFFFFu) {
                ESP_LOGW(TAG, "%s: bad UTF-8 in its Unicode table", gfx_font_files[fi].name);
                return false;
            }
            if (seq) continue;
            if (*nent >= cap) return false;
            ent[(*nent)++] = (fentry_t){ .cp = cp, .idx = (uint16_t)g, .file = (uint8_t)fi };
        }
    }
    return true;
}

static int ent_cmp(const void *a, const void *b)
{
    const fentry_t *x = a, *y = b;
    if (x->cp != y->cp) return x->cp < y->cp ? -1 : 1;
    return (int)x->file - (int)y->file;     /* the earlier file wins */
}

static void set_free(fset_t *s)
{
    if (!s) return;
    for (int i = 0; i < GFX_FONT_FILES; i++) heap_caps_free(s->f[i].buf);
    heap_caps_free(s->ent);
    free(s);
}

esp_err_t gfx_font_load(const char *dir)
{
    if (!dir) return ESP_ERR_INVALID_ARG;
    lock_once();
    if (!s_lock) return ESP_ERR_NO_MEM;

    fset_t *ns = calloc(1, sizeof *ns);
    if (!ns) return ESP_ERR_NO_MEM;
    size_t lens[GFX_FONT_FILES] = { 0 };
    uint32_t cap = 0;
    bool bad = false;
    char path[160];
    for (int i = 0; i < GFX_FONT_FILES; i++) {
        snprintf(path, sizeof path, "%s/%s", dir, gfx_font_files[i].name);
        ns->f[i].buf = read_file(path, &lens[i]);
        if (ns->f[i].buf) cap += rd32(ns->f[i].buf + 16) < 0x10000 ? rd32(ns->f[i].buf + 16) : 0;
    }
    if (cap) ns->ent = heap_caps_malloc((size_t)cap * sizeof(fentry_t),
                                        MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (cap && !ns->ent) {
        set_free(ns);
        return ESP_ERR_NO_MEM;
    }
    for (int i = 0; i < GFX_FONT_FILES; i++) {
        if (!ns->f[i].buf) continue;
        const uint32_t before = ns->nent;
        if (parse(&ns->f[i], lens[i], i, ns->ent, &ns->nent, cap)) {
            ns->loaded |= 1u << i;
        } else {
            bad = true;
            ns->nent = before;
            heap_caps_free(ns->f[i].buf);
            ns->f[i].buf = NULL;
        }
    }
    if (ns->nent) {
        qsort(ns->ent, ns->nent, sizeof(fentry_t), ent_cmp);
        uint32_t k = 0;
        for (uint32_t j = 0; j < ns->nent; j++)
            if (k == 0 || ns->ent[k - 1].cp != ns->ent[j].cp) ns->ent[k++] = ns->ent[j];
        ns->nent = k;
    }
    ESP_LOGI(TAG, "%s: %u codepoints from %d of %d files", dir, (unsigned)ns->nent,
             __builtin_popcount(ns->loaded), GFX_FONT_FILES);

    const uint32_t loaded = ns->loaded;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    fset_t *old = s_set;
    s_set = loaded ? ns : NULL;
    xSemaphoreGive(s_lock);
    set_free(old);
    if (!loaded) set_free(ns);
    s_wanted = 0;       /* asked again, of what is loaded now */

    if (bad) return ESP_ERR_INVALID_RESPONSE;
    return (loaded == (1u << GFX_FONT_FILES) - 1u) ? ESP_OK : ESP_ERR_NOT_FOUND;
}

uint32_t gfx_font_loaded(void)
{
    if (!s_lock) return 0;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    const uint32_t m = s_set ? s_set->loaded : 0;
    xSemaphoreGive(s_lock);
    return m;
}

uint32_t gfx_font_wanted(void) { return s_wanted; }

void gfx_font_wanted_clear(void) { s_wanted = 0; }

void fontfiles_missed(uint32_t cp)
{
    /* U+FFFD is a bad byte, not a character a font could have. */
    if (cp == 0xFFFD || cp < 0x20 || s_wanted) return;
    if (gfx_font_loaded() == (1u << GFX_FONT_FILES) - 1u) return;   /* nothing left to fetch */
    s_wanted = cp;
}

bool fontfiles_glyph(uint32_t cp, int *w, int *adv, uint16_t rows[GLYPH_H])
{
    if (!s_lock) return false;
    bool found = false;
    xSemaphoreTake(s_lock, portMAX_DELAY);
    const fset_t *s = s_set;
    if (s) {
        uint32_t lo = 0, hi = s->nent;
        while (lo < hi) {
            const uint32_t mid = (lo + hi) / 2;
            if (s->ent[mid].cp < cp) lo = mid + 1;
            else hi = mid;
        }
        if (lo < s->nent && s->ent[lo].cp == cp) {
            const ffile_t *f = &s->f[s->ent[lo].file];
            const uint32_t g = s->ent[lo].idx;
            const uint8_t *q = f->bits + (size_t)g * f->charsize;
            const int rb = (int)(f->width + 7) / 8;
            for (int y = 0; y < GLYPH_H; y++) {
                /* MSB leftmost in the file; bit 0 leftmost here. */
                const uint32_t v = rb == 1 ? (uint32_t)q[y] << 8 : ((uint32_t)q[2 * y] << 8) | q[2 * y + 1];
                uint16_t r = 0;
                for (uint32_t x = 0; x < f->width; x++)
                    if (v & (0x8000u >> x)) r |= (uint16_t)(1u << x);
                rows[y] = r;
            }
            if (f->adv) {
                *w = *adv = f->adv[g];
            } else {
                *w = (int)f->width;
                *adv = *w + 1;
            }
            found = true;
        }
    }
    xSemaphoreGive(s_lock);
    return found;
}

#else  /* !CONFIG_FECKLESS_GFX_FONT_FILES */

esp_err_t gfx_font_load(const char *dir) { (void)dir; return ESP_ERR_NOT_SUPPORTED; }
uint32_t gfx_font_loaded(void) { return 0; }
uint32_t gfx_font_wanted(void) { return 0; }
void gfx_font_wanted_clear(void) {}
void fontfiles_missed(uint32_t cp) { (void)cp; }
bool fontfiles_glyph(uint32_t cp, int *w, int *adv, uint16_t rows[12])
{
    (void)cp; (void)w; (void)adv; (void)rows;
    return false;
}

#endif
