/* SPDX-License-Identifier: MIT
 *
 * feckless_keyboard (8011): the staggered keyboard. The gfx calls are
 * recorded, not drawn, with the real gfx.h's GFX_GLYPH_H, and what was
 * drawn is the reference the taps are checked against:
 *
 *   - the stagger: each row's first key where an ANSI keyboard has it, in
 *     quarters of a key, at Spurious's width and at a landscape one;
 *   - drawing and tapping agree: every pixel of the band, in every state,
 *     taps the key drawn over it (its label, or shift / #+ / del), and the
 *     stagger's gaps tap nothing;
 *   - shift: off, once, lock, off; once is used up by a character and not
 *     by del, #+ or a symbol; lock is capitals only;
 *   - every printable ASCII character but space has a key;
 *   - kbd_edit(), and taps off the band.
 *
 *   make -C components/feckless_keyboard/test
 *   make -C components/feckless_keyboard/test preview   (render.c: PPMs)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gfx.h"
#include "feckless_keyboard.h"

/* ---- recorded gfx ------------------------------------------------------- */

typedef struct { char op; int x, y, w, h, scale; uint16_t col; char s[8]; } call_t;
#define MAXCALLS 256
static call_t calls[MAXCALLS];
static int ncalls;

void gfx_fill_rect(int x, int y, int w, int h, uint16_t c)
{
    if (ncalls < MAXCALLS) calls[ncalls++] = (call_t){ 'r', x, y, w, h, 0, c, "" };
}

void gfx_draw_text(int x, int y, const char *s, int scale, int max_w, uint16_t c)
{
    (void)max_w;
    if (ncalls < MAXCALLS) {
        call_t k = { 't', x, y, 0, 0, scale, c, "" };
        snprintf(k.s, sizeof k.s, "%s", s);
        calls[ncalls++] = k;
    }
}

int gfx_text_w(const char *s, int scale)
{
    return (int)strlen(s) * GFX_GLYPH_W(scale);
}

/* ---- the drawn keys ----------------------------------------------------- */

/* A key as kbd_draw() drew it: its rectangle (gfx_fill_rect, inset two
 * pixels each side) widened back to its span, and the label after it. */
typedef struct { int x0, x1, y0, y1; uint16_t bg; char label[8]; } drawn_t;
static drawn_t keys[64];
static int nkeys;

static void draw(const kbd_t *k)
{
    ncalls = 0;
    kbd_draw(k);
    nkeys = 0;
    for (int i = 0; i + 1 < ncalls; i += 2) {
        if (calls[i].op != 'r' || calls[i + 1].op != 't') { nkeys = -1; return; }
        drawn_t *d = &keys[nkeys++];
        d->x0 = calls[i].x - 2; d->x1 = calls[i].x + calls[i].w + 2;
        d->y0 = calls[i].y - 2; d->y1 = calls[i].y + calls[i].h + 2;
        d->bg = calls[i].col;
        snprintf(d->label, sizeof d->label, "%s", calls[i + 1].s);
    }
}

/* The code point a UTF-8 label starts with. */
static int cp(const char *s)
{
    const unsigned char *p = (const unsigned char *)s;
    if (p[0] < 0x80) return p[0];
    if (p[0] < 0xE0) return (p[0] & 0x1F) << 6 | (p[1] & 0x3F);
    return (p[0] & 0x0F) << 12 | (p[1] & 0x3F) << 6 | (p[2] & 0x3F);
}

/* What a tap on a drawn key should give. 9038: the page key's labels,
 * and code points. */
static int expect(const drawn_t *d)
{
    static const char *const state[] = { "shift", "SHIFT", "#+", "ab", "\xC3\xA0\xC3\xA9", "ABC",
                                         "\xE3\x81\x8B\xE3\x81\xAA" };
    for (unsigned i = 0; i < sizeof state / sizeof state[0]; i++)
        if (!strcmp(d->label, state[i])) return KBD_STATE;
    if (!strcmp(d->label, "del")) return KBD_DEL;
    return cp(d->label);
}

static const drawn_t *drawn_at(int x, int y)
{
    for (int i = 0; i < nkeys; i++)
        if (x >= keys[i].x0 && x < keys[i].x1 && y >= keys[i].y0 && y < keys[i].y1) return &keys[i];
    return NULL;
}

static const drawn_t *drawn_label(const char *label)
{
    for (int i = 0; i < nkeys; i++)
        if (!strcmp(keys[i].label, label)) return &keys[i];
    return NULL;
}

/* ---- tests -------------------------------------------------------------- */

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { failures++; printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                              printf(__VA_ARGS__); printf("\n"); } } while (0)

#define C_KEY  0x31C9
#define C_TEXT 0xEF7D
#define C_ON   0x7A05

/* Spurious's: 720 wide, 88 px rows, labels at scale 3. */
static kbd_t spurious(void)
{
    return (kbd_t){ .x = 0, .y = 840, .w = 720, .key_h = 88, .scale = 3,
                    .key = C_KEY, .text = C_TEXT, .on = C_ON };
}

/* A tap on a copy, so probing does not change the keyboard. */
static int hit(const kbd_t *k, int x, int y)
{
    kbd_t c = *k;
    return kbd_hit(&c, x, y);
}

static void test_stagger(int x, int w)
{
    kbd_t k = spurious();
    k.x = x;
    k.w = w;
    draw(&k);
    CHECK(nkeys == 43, "%d keys drawn at width %d", nkeys, w);
    /* first key of each row, in quarters of a key, as ANSI has them */
    static const struct { const char *label; int q; } first[] = {
        { "1", 0 }, { "q", 2 }, { "#+", 0 }, { "a", 3 }, { "shift", 0 }, { "z", 5 }, { "del", 41 },
    };
    for (unsigned i = 0; i < sizeof first / sizeof first[0]; i++) {
        const drawn_t *d = drawn_label(first[i].label);
        int want = x + (int)(((long)first[i].q * w) / 44);
        CHECK(d && d->x0 == want, "width %d: \"%s\" at %d, want %d", w, first[i].label, d ? d->x0 : -1, want);
    }
    /* q is half a key right of 1, a a quarter right of q, z half right of a */
    const drawn_t *one = drawn_label("1"), *q = drawn_label("q"), *a = drawn_label("a"), *z = drawn_label("z");
    int u = w / KBD_UNITS;
    CHECK(one && q && a && z, "the four rows' first letters");
    if (one && q && a && z) {
        CHECK(abs((q->x0 - one->x0) - u / 2) <= 1, "q - 1 = %d, half a key %d", q->x0 - one->x0, u / 2);
        CHECK(abs((a->x0 - q->x0) - u / 4) <= 1, "a - q = %d, a quarter %d", a->x0 - q->x0, u / 4);
        CHECK(abs((z->x0 - a->x0) - u / 2) <= 1, "z - a = %d, half a key %d", z->x0 - a->x0, u / 2);
    }
    /* no key past the band, none overlapping in its row */
    for (int i = 0; i < nkeys; i++) {
        CHECK(keys[i].x0 >= x && keys[i].x1 <= x + w, "\"%s\" outside the band", keys[i].label);
        for (int j = i + 1; j < nkeys; j++)
            if (keys[i].y0 == keys[j].y0)
                CHECK(keys[i].x1 <= keys[j].x0 || keys[j].x1 <= keys[i].x0,
                      "\"%s\" and \"%s\" overlap", keys[i].label, keys[j].label);
    }
}

/* Every pixel of the band, in each state and (9038) each layout and page:
 * the drawn key's tap, or nothing. */
static void test_every_pixel(void)
{
    static const struct { uint8_t shift; bool sym, alt; } st[] = {
        { KBD_SHIFT_OFF, false, false }, { KBD_SHIFT_ONCE, false, false }, { KBD_SHIFT_LOCK, false, false },
        { KBD_SHIFT_OFF, true, false }, { KBD_SHIFT_OFF, false, true }, { KBD_SHIFT_ONCE, false, true },
        { KBD_SHIFT_LOCK, false, true },
    };
    long taps = 0, gaps = 0;
    for (unsigned s = 0; s < 7 * KBD_LAYOUT_COUNT; s++) {
        kbd_t k = spurious();
        k.layout = (uint8_t)(s / 7);
        k.shift = st[s % 7].shift;
        k.symbols = st[s % 7].sym;
        k.alt = st[s % 7].alt;
        draw(&k);
        for (int y = k.y; y < k.y + kbd_h(&k); y++)
            for (int x = k.x; x < k.x + k.w; x++) {
                const drawn_t *d = drawn_at(x, y);
                int want = d ? expect(d) : KBD_NONE;
                int got = hit(&k, x, y);
                if (got != want) {
                    CHECK(0, "state %u, (%d,%d): tap %d, drawn \"%s\"", s, x, y, got, d ? d->label : "(gap)");
                    return;
                }
                taps++;
                gaps += !d;
            }
    }
    printf("  %ld taps the same as the keys drawn under them (%ld in the stagger's gaps)\n", taps, gaps);
}

static void test_shift(void)
{
    kbd_t k = spurious();
    draw(&k);
    const drawn_t *sh = drawn_label("shift"), *qk = drawn_label("q"), *one = drawn_label("1"),
                  *del = drawn_label("del"), *sym = drawn_label("#+");
    CHECK(sh && qk && one && del && sym, "keys found");
    if (!(sh && qk && one && del && sym)) return;
    int shx = sh->x0 + 5, shy = sh->y0 + 5, qx = qk->x0 + 5, qy = qk->y0 + 5;
    int ox = one->x0 + 5, oy = one->y0 + 5, dx = del->x0 + 5, dy = del->y0 + 5;
    int yx = sym->x0 + 5, yy = sym->y0 + 5;

    CHECK(kbd_hit(&k, qx, qy) == 'q', "q");
    CHECK(kbd_hit(&k, shx, shy) == KBD_STATE && k.shift == KBD_SHIFT_ONCE, "shift once");
    draw(&k);
    CHECK(drawn_label("Q") && drawn_label("!") && drawn_label("\"") && drawn_label("<"), "once: labels shifted");
    CHECK(drawn_label("shift") && drawn_label("shift")->bg == C_ON, "once: shift lit");
    CHECK(kbd_hit(&k, dx, dy) == KBD_DEL && k.shift == KBD_SHIFT_ONCE, "del keeps a shift for one key");
    CHECK(kbd_hit(&k, ox, oy) == '!' && k.shift == KBD_SHIFT_OFF, "once: 1 is ! and the shift is used");
    CHECK(kbd_hit(&k, qx, qy) == 'q', "then q again");

    kbd_hit(&k, shx, shy);
    CHECK(kbd_hit(&k, shx, shy) == KBD_STATE && k.shift == KBD_SHIFT_LOCK, "shift twice locks");
    draw(&k);
    CHECK(drawn_label("SHIFT") && drawn_label("Q") && drawn_label("1") && drawn_label("'"),
          "lock: SHIFT, capitals, digits and ' as they are");
    CHECK(kbd_hit(&k, qx, qy) == 'Q' && kbd_hit(&k, qx, qy) == 'Q', "lock stays: Q Q");
    CHECK(kbd_hit(&k, ox, oy) == '1', "lock is capitals only: 1");
    CHECK(kbd_hit(&k, shx, shy) == KBD_STATE && k.shift == KBD_SHIFT_OFF, "a third time, off");

    CHECK(kbd_hit(&k, yx, yy) == KBD_STATE && k.symbols, "#+ on");
    draw(&k);
    CHECK(drawn_label("ab") && drawn_label("ab")->bg == C_ON && drawn_label("=") && drawn_label("`"),
          "symbol page: ab lit, = and `");
    CHECK(kbd_hit(&k, qx, qy) == '=', "q's place is =");
    kbd_hit(&k, shx, shy);
    CHECK(kbd_hit(&k, qx, qy) == '=' && k.shift == KBD_SHIFT_ONCE, "symbols ignore a shift, and keep it");
    CHECK(kbd_hit(&k, ox, oy) == '1', "the symbol page's number row is digits");
    yx = drawn_label("ab")->x0 + 5;
    CHECK(kbd_hit(&k, yx, yy) == KBD_STATE && !k.symbols, "ab: back");
    CHECK(kbd_hit(&k, qx, qy) == 'Q', "and the kept shift is for that");
}

/* Every printable ASCII character but space, somewhere. */
static void test_coverage(void)
{
    bool have[128] = { false };
    static const struct { uint8_t shift; bool sym; } st[] = {
        { KBD_SHIFT_OFF, false }, { KBD_SHIFT_ONCE, false }, { KBD_SHIFT_LOCK, false }, { KBD_SHIFT_OFF, true },
    };
    for (unsigned s = 0; s < 4; s++) {
        kbd_t k = spurious();
        k.shift = st[s].shift;
        k.symbols = st[s].sym;
        draw(&k);
        for (int i = 0; i < nkeys; i++) {
            int c = hit(&k, (keys[i].x0 + keys[i].x1) / 2, (keys[i].y0 + keys[i].y1) / 2);
            if (c > 0 && c < 128) have[c] = true;
        }
    }
    int missing = 0;
    for (int c = 0x21; c < 0x7f; c++)
        if (!have[c]) { printf("  no key for '%c'\n", c); missing++; }
    CHECK(!missing, "%d printable characters have no key", missing);
}

static void test_outside(void)
{
    kbd_t k = spurious();
    CHECK(hit(&k, 360, k.y - 1) == KBD_NONE, "above the band");
    CHECK(hit(&k, 360, k.y + kbd_h(&k)) == KBD_NONE, "below the band");
    CHECK(hit(&k, -1, k.y + 10) == KBD_NONE, "left of the band");
    CHECK(hit(&k, k.w, k.y + 10) == KBD_NONE, "right of the band");
    CHECK(kbd_h(&k) == 4 * 88, "kbd_h %d", kbd_h(&k));
    kbd_t narrow = k;
    narrow.w = 40;  /* narrower than a quarter-key grid */
    CHECK(hit(&narrow, 1, k.y + 1) == KBD_NONE, "a band too narrow for keys");
    kbd_t s1 = k;
    s1.scale = 1;   /* the modifiers' smaller labels stop at 1 */
    draw(&s1);
    for (int i = 0; i < ncalls; i++)
        if (calls[i].op == 't') CHECK(calls[i].scale >= 1, "label scale %d", calls[i].scale);
}

static void test_edit(void)
{
    char t[4] = "";
    kbd_edit(t, sizeof t, KBD_DEL);
    CHECK(!strcmp(t, ""), "del on nothing");
    kbd_edit(t, sizeof t, 'a');
    kbd_edit(t, sizeof t, KBD_STATE);
    kbd_edit(t, sizeof t, 'b');
    kbd_edit(t, sizeof t, 'c');
    CHECK(!strcmp(t, "abc"), "three in four bytes, KBD_STATE nothing: \"%s\"", t);
    kbd_edit(t, sizeof t, 'd');
    CHECK(!strcmp(t, "abc"), "a fourth does not fit: \"%s\"", t);
    kbd_edit(t, sizeof t, KBD_NONE);
    kbd_edit(t, sizeof t, KBD_DEL);
    CHECK(!strcmp(t, "ab"), "del: \"%s\"", t);
}

/* ---- 9038 -------------------------------------------------------------- */

static void tap_label(kbd_t *k, const char *label, int *out)
{
    draw(k);
    const drawn_t *d = drawn_label(label);
    CHECK(d != NULL, "no key \"%s\" (layout %d)", label, k->layout);
    *out = d ? kbd_hit(k, d->x0 + 5, d->y0 + 5) : KBD_NONE;
}

static void test_layouts(void)
{
    CHECK(kbd_layout_for(NULL) == KBD_LAYOUT_EN, "NULL");
    CHECK(kbd_layout_for("en") == KBD_LAYOUT_EN, "en");
    CHECK(kbd_layout_for("fr") == KBD_LAYOUT_FR, "fr");
    CHECK(kbd_layout_for("pt-BR") == KBD_LAYOUT_PT, "pt-BR");
    CHECK(kbd_layout_for("zh-CN") == KBD_LAYOUT_ZH, "zh-CN");
    CHECK(kbd_layout_for("ja") == KBD_LAYOUT_JA, "ja");
    CHECK(kbd_layout_for("french") == KBD_LAYOUT_EN, "french");
    CHECK(kbd_layout_for("de") == KBD_LAYOUT_EN, "de");

    /* French: letters, àé, #+, ab */
    kbd_t k = spurious();
    k.layout = KBD_LAYOUT_FR;
    int c;
    tap_label(&k, "\xC3\xA0\xC3\xA9", &c);
    CHECK(c == KBD_STATE && k.alt && !k.symbols, "fr: àé to the accents");
    draw(&k);
    CHECK(drawn_label("\xC3\xA0") && drawn_label("\xC5\x93") && drawn_label("\xC3\xA7"), "fr: à œ ç drawn");
    CHECK(drawn_label("#+") && drawn_label("#+")->bg == C_ON, "fr accents: #+ next, lit");
    tap_label(&k, "\xC3\xA9", &c);
    CHECK(c == 0xE9, "é is U+00E9: %#x", c);
    tap_label(&k, "shift", &c);
    tap_label(&k, "\xC3\x89", &c);              /* É */
    CHECK(c == 0xC9 && k.shift == KBD_SHIFT_OFF, "shift é: É, the shift used: %#x", c);
    tap_label(&k, "shift", &c);
    tap_label(&k, "\xC5\x92", &c);              /* Œ */
    CHECK(c == 0x152, "Œ %#x", c);
    tap_label(&k, "shift", &c);
    tap_label(&k, "shift", &c);
    tap_label(&k, "\xC5\xB8", &c);              /* Ÿ, caps lock */
    CHECK(c == 0x178 && k.shift == KBD_SHIFT_LOCK, "lock: Ÿ %#x", c);
    tap_label(&k, "\xC2\xAB", &c);              /* « stays under lock */
    CHECK(c == 0xAB, "« %#x", c);
    tap_label(&k, "SHIFT", &c);
    tap_label(&k, "#+", &c);
    CHECK(c == KBD_STATE && k.symbols && !k.alt, "fr: #+ to the symbols");
    tap_label(&k, "ab", &c);
    CHECK(c == KBD_STATE && !k.symbols && !k.alt, "fr: ab back to the letters");

    /* an accent page's unused slot keeps its letter */
    k = spurious();
    k.layout = KBD_LAYOUT_IT;
    k.alt = true;
    tap_label(&k, "m", &c);
    CHECK(c == 'm', "it accents: m stays m");

    /* English keeps two pages */
    k = spurious();
    tap_label(&k, "#+", &c);
    tap_label(&k, "ab", &c);
    CHECK(!k.symbols && !k.alt, "en: two pages");

    /* Japanese: kana, #+, ABC, かな */
    k = spurious();
    k.layout = KBD_LAYOUT_JA;
    tap_label(&k, "#+", &c);
    CHECK(k.symbols, "ja: #+");
    tap_label(&k, "ABC", &c);
    CHECK(!k.symbols && k.alt, "ja: ABC");
    tap_label(&k, "\xE3\x81\x8B\xE3\x81\xAA", &c);
    CHECK(!k.symbols && !k.alt, "ja: back to kana");
}

static void test_utf8_edit(void)
{
    char t[8] = "";
    kbd_edit(t, sizeof t, 0xE9);
    kbd_edit(t, sizeof t, 0x20AC);
    CHECK(!strcmp(t, "\xC3\xA9\xE2\x82\xAC"), "é€");
    kbd_edit(t, sizeof t, 0x3042);              /* 3 more: 8 bytes with the 0, no room */
    CHECK(!strcmp(t, "\xC3\xA9\xE2\x82\xAC"), "あ does not fit");
    kbd_edit(t, sizeof t, 'a');
    kbd_edit(t, sizeof t, 'b');
    CHECK(!strcmp(t, "\xC3\xA9\xE2\x82\xAC" "ab"), "ab fits");
    kbd_edit(t, sizeof t, KBD_DEL);
    kbd_edit(t, sizeof t, KBD_DEL);
    kbd_edit(t, sizeof t, KBD_DEL);
    CHECK(!strcmp(t, "\xC3\xA9"), "del takes € whole: \"%s\"", t);
    kbd_edit(t, sizeof t, KBD_DEL);
    CHECK(!strcmp(t, ""), "and é");
}

/* romaji typed a key at a time */
static void romaji_is(const char *keys_typed, const char *want, bool abc)
{
    kbd_t k = spurious();
    k.layout = KBD_LAYOUT_JA;
    k.alt = abc;
    char t[64] = "";
    for (const char *p = keys_typed; *p; p++) kbd_type(&k, t, sizeof t, *p == '<' ? KBD_DEL : *p);
    CHECK(!strcmp(t, want), "\"%s\": \"%s\", want \"%s\"", keys_typed, t, want);
}

static void test_romaji(void)
{
    romaji_is("ka", "か", false);
    romaji_is("k", "k", false);                         /* waiting */
    romaji_is("nihongo", "にほんご", false);
    romaji_is("kanji", "かんじ", false);
    romaji_is("shinbun", "しんぶn", false);          /* the last n waits */
    romaji_is("shinbunn", "しんぶん", false);
    romaji_is("hon", "ほn", false);                     /* n waits */
    romaji_is("honn", "ほん", false);
    romaji_is("hon'", "ほん", false);
    romaji_is("kitte", "きって", false);
    romaji_is("matcha", "まっちゃ", false);
    romaji_is("kyouto", "きょうと", false);
    romaji_is("tsukue", "つくえ", false);
    romaji_is("chiizu", "ちいず", false);
    romaji_is("ra-men", "らーめn", false);
    romaji_is("ra-menn", "らーめん", false);
    romaji_is("KOHI-", "コヒー", false);                /* capitals: katakana */
    romaji_is("Tokyo", "トきょ", false);                /* each syllable by its own first letter */
    romaji_is("kyaq", "きゃq", false);                  /* not romaji: as typed */
    romaji_is("ka<", "", false);                        /* del takes か whole */
    romaji_is("kak<", "か", false);
    romaji_is("ka", "ka", true);                        /* ABC: as typed */
    romaji_is("ka-", "ka-", true);
    /* never past the buffer */
    kbd_t k = spurious();
    k.layout = KBD_LAYOUT_JA;
    char t[7] = "";
    for (int i = 0; i < 20; i++) kbd_type(&k, t, sizeof t, "kakikukeko"[i % 10]);
    CHECK(strlen(t) < sizeof t, "bounded: %zu", strlen(t));
    /* other layouts convert nothing */
    k.layout = KBD_LAYOUT_FR;
    char u[8] = "";
    kbd_type(&k, u, sizeof u, 'k');
    kbd_type(&k, u, sizeof u, 'a');
    CHECK(!strcmp(u, "ka"), "fr: ka");
}

int main(void)
{
    test_stagger(0, 720);       /* Spurious, portrait */
    test_stagger(100, 1280);    /* landscape, moved */
    test_stagger(0, 725);       /* not a multiple of 44 */
    test_every_pixel();
    test_shift();
    test_coverage();
    test_outside();
    test_edit();
    test_layouts();
    test_utf8_edit();
    test_romaji();
    if (failures) {
        printf("kbdtest: %d failed\n", failures);
        return 1;
    }
    printf("kbdtest: all passed\n");
    return 0;
}
