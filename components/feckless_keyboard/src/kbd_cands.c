/* SPDX-License-Identifier: MIT
 *
 * kbd_cands.c -- see feckless_keyboard.h's 9039 part: the candidate strip,
 * and the sorted table's binary search.
 *
 * Drawing and tapping both go through strip(), which places the shown
 * candidates, so they cannot disagree (as key_x() does for the keys).
 */
#include <stdio.h>
#include <string.h>

#include "feckless_keyboard.h"
#include "gfx.h"

#define TAIL_JA     12          /* kana looked up at most */
#define TAIL_ZH     24          /* pinyin letters */
#define ARROW_W(k)  (GFX_GLYPH_W((k)->scale) * 2 + 16)
#define PAD         14

/* ---- the text's tail --------------------------------------------------- */

/* Hiragana U+3041..3096 (E3 81 81 .. E3 82 96) or ー U+30FC (E3 83 BC). */
static bool kana_at(const unsigned char *p)
{
    if (p[0] != 0xE3) return false;
    const int c = (p[1] & 0x3F) << 6 | (p[2] & 0x3F);
    return (c >= 0x041 && c <= 0x096) || c == 0x0FC;
}

static bool ja_tail(const kbd_t *k)
{
    return k->layout == KBD_LAYOUT_JA && !k->alt && !k->symbols;
}

static bool zh_tail(const kbd_t *k)
{
    return k->layout == KBD_LAYOUT_ZH && !k->symbols;
}

/* Where the reading at the end of text starts, and how long; false none. */
static bool tail(const kbd_t *k, const char *text, size_t *from, size_t *len)
{
    const size_t l = strlen(text);
    size_t s = l;
    if (ja_tail(k)) {
        while (s >= 3 && (l - s) / 3 < TAIL_JA && kana_at((const unsigned char *)text + s - 3)) s -= 3;
    } else if (zh_tail(k)) {
        while (s > 0 && l - s < TAIL_ZH && text[s - 1] >= 'a' && text[s - 1] <= 'z') s--;
    }
    *from = s;
    *len = l - s;
    return l > s;
}

/* Hiragana's UTF-8 to katakana's, ー as it is: U+3041.. is U+30A1.. */
static void katakana(const char *in, size_t n, char *out)
{
    for (size_t i = 0; i + 2 < n + 2 && i < n; i += 3) {
        int c = (in[i + 1] & 0x3F) << 6 | (in[i + 2] & 0x3F);
        if (c <= 0x096) c += 0x60;
        c += 0x3000;
        out[i] = (char)0xE3;
        out[i + 1] = (char)(0x80 | ((c >> 6) & 0x3F));
        out[i + 2] = (char)(0x80 | (c & 0x3F));
    }
    out[n] = 0;
}

/* The n'th candidate in list and its length; NULL past the end. */
static const char *cand(const kbd_cands_t *c, int n, size_t *len)
{
    const char *p = c->list;
    for (int i = 0; i < n; i++) {
        p = strchr(p, '\t');
        if (!p) return NULL;
        p++;
    }
    if (n >= c->n) return NULL;
    *len = strcspn(p, "\t");
    return p;
}

void kbd_cands_update(const kbd_t *k, const char *text)
{
    kbd_cands_t *c = k->cands;
    if (!c) return;
    c->n = c->first = c->more = 0;
    c->from = c->len = 0;
    c->list[0] = 0;
    size_t from, len;
    if (!c->lookup || !tail(k, text, &from, &len)) return;
    const size_t step = ja_tail(k) ? 3 : 1;
    char key[TAIL_ZH * 3 + 1];
    /* the whole tail, then shorter starts of it */
    for (size_t l = len; l >= step; l -= step) {
        memcpy(key, text + from, l);
        key[l] = 0;
        int n = c->lookup(c->ctx, key, c->list, sizeof c->list);
        if (n > 0) {
            c->n = n;
            c->from = (uint16_t)from;
            c->len = (uint16_t)l;
            break;
        }
    }
    /* Japanese: the reading in katakana, last -- or alone, when nothing
     * else matched, for the whole tail */
    if (ja_tail(k)) {
        if (!c->n) {
            c->from = (uint16_t)from;
            c->len = (uint16_t)len;
        }
        char kt[TAIL_JA * 3 + 1];
        katakana(text + c->from, c->len, kt);
        const size_t have = strlen(c->list), add = strlen(kt) + (c->n ? 1 : 0);
        if (have + add < sizeof c->list) {
            if (c->n) c->list[have] = '\t';
            memcpy(c->list + have + (c->n ? 1 : 0), kt, strlen(kt) + 1);
            c->n++;
        }
    }
}

/* ---- the strip ---------------------------------------------------------- */

/* Place the shown candidates: for each from c->first, its x and width,
 * until the strip is full; sets c->more. at: a tap's x, or -1. Returns
 * the candidate at `at`, -1 none, -2 "<", -3 ">". */
static int strip(const kbd_t *k, int at, bool draw)
{
    kbd_cands_t *c = k->cands;
    const int y = k->y - c->h, aw = ARROW_W(k), gh = GFX_GLYPH_H(k->scale);
    int x = k->x, right = k->x + k->w;
    if (c->first > 0) {
        if (draw) {
            gfx_draw_text(x + (aw - gfx_text_w("<", k->scale)) / 2, y + (c->h - gh) / 2, "<", k->scale, aw,
                          k->text);
        }
        if (at >= x && at < x + aw) return -2;
        x += aw;
    }
    int i = c->first;
    for (; i < c->n; i++) {
        size_t l;
        const char *p = cand(c, i, &l);
        char w[128];
        if (!p || l >= sizeof w) break;
        memcpy(w, p, l);
        w[l] = 0;
        const int ww = gfx_text_w(w, k->scale) + 2 * PAD;
        /* room for ">" unless this is the last */
        const int limit = i + 1 < c->n ? right - aw : right;
        if (x + ww > limit && i > c->first) break;
        if (draw) {
            gfx_draw_text(x + PAD, y + (c->h - gh) / 2, w, k->scale, ww - PAD, k->text);
            gfx_fill_rect(x + ww - 1, y + 8, 2, c->h - 16, k->key);
        }
        if (at >= x && at < x + ww) return i;
        x += ww;
    }
    c->more = i;
    if (i < c->n) {
        if (draw) {
            gfx_draw_text(right - aw + (aw - gfx_text_w(">", k->scale)) / 2, y + (c->h - gh) / 2, ">", k->scale,
                          aw, k->text);
        }
        if (at >= right - aw && at < right) return -3;
    }
    return -1;
}

void kbd_cands_draw(const kbd_t *k)
{
    kbd_cands_t *c = k->cands;
    if (!c || c->h <= 0) return;
    gfx_fill_rect(k->x, k->y - c->h, k->w, c->h, c->bg);
    if (c->n) strip(k, -1, true);
}

bool kbd_cands_tap(const kbd_t *k, char *text, size_t size, int tx, int ty)
{
    kbd_cands_t *c = k->cands;
    if (!c || c->h <= 0 || ty < k->y - c->h || ty >= k->y || tx < k->x || tx >= k->x + k->w) return false;
    if (!c->n) return true;
    const int r = strip(k, tx, false);
    if (r == -2) {
        /* back a strip's worth: from the start, the page that ends here */
        int f = 0;
        const int here = c->first;
        for (;;) {
            c->first = f;
            (void)strip(k, -1, false);
            if (c->more >= here || c->more <= f) break;
            f = c->more;
        }
        c->first = f;
        (void)strip(k, -1, false);
        return true;
    }
    if (r == -3) {
        c->first = c->more;
        return true;
    }
    if (r < 0) return true;
    size_t l;
    const char *p = cand(c, r, &l);
    const size_t tl = strlen(text);
    if (!p || c->from + c->len > tl) return true;
    const size_t rest = tl - c->from - c->len;
    if (c->from + l + rest + 1 > size) return true;     /* no room: as it was */
    char w[128];
    if (l >= sizeof w) return true;
    memcpy(w, p, l);
    memmove(text + c->from + l, text + c->from + c->len, rest + 1);
    memcpy(text + c->from, w, l);
    kbd_cands_update(k, text);
    return true;
}

/* ---- the table ---------------------------------------------------------- */

/* The start of the first line at or after pos. */
static long line_at(FILE *f, long pos, long size)
{
    if (pos <= 0) return 0;
    if (fseek(f, pos - 1, SEEK_SET)) return size;
    char b[256];
    for (;;) {
        const size_t n = fread(b, 1, sizeof b, f);
        if (!n) return size;
        const char *nl = memchr(b, '\n', n);
        if (nl) return pos + (long)(nl - b);
        pos += (long)n;
    }
}

/* The key of the line at pos into key (cap). */
static void key_at(FILE *f, long pos, char *key, size_t cap)
{
    key[0] = 0;
    if (fseek(f, pos, SEEK_SET)) return;
    const size_t n = fread(key, 1, cap - 1, f);
    key[n] = 0;
    key[strcspn(key, "\t\n")] = 0;
}

int kbd_ime_lookup(void *fp, long size, const char *key, char *out, size_t cap)
{
    FILE *f = fp;
    if (!f || !key[0] || cap < 2) return 0;
    out[0] = 0;
    char k[256];
    long lo = 0, hi = size;
    /* lo: a line start before or at the key's; hi: one past it */
    while (hi - lo > 4096) {
        const long s = line_at(f, lo + (hi - lo) / 2, size);
        if (s >= hi) {
            hi = lo + (hi - lo) / 2;
            continue;
        }
        key_at(f, s, k, sizeof k);
        if (strcmp(k, key) < 0) lo = s;
        else hi = s + 1;
    }
    /* the rest, a line at a time */
    if (fseek(f, lo, SEEK_SET)) return 0;
    static char line[4096 + 256];
    const size_t kl = strlen(key);
    long pos = lo;
    while (pos < size && pos <= hi) {
        if (fseek(f, pos, SEEK_SET) || !fgets(line, sizeof line, f)) return 0;
        const size_t ll = strlen(line);
        const int cmp = strncmp(line, key, kl);
        if (cmp == 0 && line[kl] == '\t') {
            const char *w = line + kl + 1;
            size_t wl = strcspn(w, "\n");
            if (wl >= cap) {
                /* whole candidates only */
                wl = cap - 1;
                while (wl > 0 && w[wl] != '\t') wl--;
            }
            memcpy(out, w, wl);
            out[wl] = 0;
            int n = wl ? 1 : 0;
            for (size_t i = 0; i < wl; i++) n += out[i] == '\t';
            return n;
        }
        if (cmp > 0 || (cmp == 0 && (unsigned char)line[kl] > '\t')) return 0;   /* past it */
        pos += (long)ll;
    }
    return 0;
}
