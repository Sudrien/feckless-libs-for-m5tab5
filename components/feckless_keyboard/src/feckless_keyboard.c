/* SPDX-License-Identifier: MIT
 *
 * See feckless_keyboard.h. Each key is a span of the band in quarters of
 * a key (QUARTERS across), so the stagger is exact at any width; drawing
 * and hit-testing both go through key_x(), so they cannot disagree.
 *
 * 9038: a key types a code point; the letter keys carry a slot (0-25,
 * q..p, a..l, z..m) into the layout's accent page; kbd_type() converts
 * romaji to kana for Japanese.
 */
#include "feckless_keyboard.h"

#include <string.h>

#include "gfx.h"

#define QUARTERS    (KBD_UNITS * 4)

enum { K_CHAR, K_SHIFT, K_SYM, K_DEL };

typedef struct {
    uint8_t q0, q1;         /* from, to, in quarters of a key */
    uint8_t kind;
    char c;                 /* typed */
    char sc;                /* with shift */
    char yc;                /* on the symbol page */
    int8_t slot;            /* 9038: the accent page's, or -1 */
} kkey_t;

#define ROW0_N  11
#define ROW1_N  10
#define ROW2_N  11
#define ROW3_N  11

/* The number row: from the left edge. Its shifted symbols are a US
 * keyboard's; the symbol page leaves it as it is. */
static const kkey_t row0[ROW0_N] = {
    {  0,  4, K_CHAR, '1', '!', '1', -1 }, {  4,  8, K_CHAR, '2', '@', '2', -1 },
    {  8, 12, K_CHAR, '3', '#', '3', -1 }, { 12, 16, K_CHAR, '4', '$', '4', -1 },
    { 16, 20, K_CHAR, '5', '%', '5', -1 }, { 20, 24, K_CHAR, '6', '^', '6', -1 },
    { 24, 28, K_CHAR, '7', '&', '7', -1 }, { 28, 32, K_CHAR, '8', '*', '8', -1 },
    { 32, 36, K_CHAR, '9', '(', '9', -1 }, { 36, 40, K_CHAR, '0', ')', '0', -1 },
    { 40, 44, K_CHAR, '-', '_', '-', -1 },
};
/* q to p, half a key in. */
static const kkey_t row1[ROW1_N] = {
    {  2,  6, K_CHAR, 'q', 'Q', '=', 0 }, {  6, 10, K_CHAR, 'w', 'W', '+', 1 },
    { 10, 14, K_CHAR, 'e', 'E', '[', 2 }, { 14, 18, K_CHAR, 'r', 'R', ']', 3 },
    { 18, 22, K_CHAR, 't', 'T', '{', 4 }, { 22, 26, K_CHAR, 'y', 'Y', '}', 5 },
    { 26, 30, K_CHAR, 'u', 'U', '\\', 6 }, { 30, 34, K_CHAR, 'i', 'I', '|', 7 },
    { 34, 38, K_CHAR, 'o', 'O', ';', 8 }, { 38, 42, K_CHAR, 'p', 'P', ':', 9 },
};
/* a to l, a quarter further; #+ in the stagger's space before it. */
static const kkey_t row2[ROW2_N] = {
    {  0,  3, K_SYM, 0, 0, 0, -1 },
    {  3,  7, K_CHAR, 'a', 'A', '`', 10 }, {  7, 11, K_CHAR, 's', 'S', '~', 11 },
    { 11, 15, K_CHAR, 'd', 'D', '/', 12 }, { 15, 19, K_CHAR, 'f', 'F', '?', 13 },
    { 19, 23, K_CHAR, 'g', 'G', '@', 14 }, { 23, 27, K_CHAR, 'h', 'H', '#', 15 },
    { 27, 31, K_CHAR, 'j', 'J', '$', 16 }, { 31, 35, K_CHAR, 'k', 'K', '%', 17 },
    { 35, 39, K_CHAR, 'l', 'L', '&', 18 }, { 39, 43, K_CHAR, '\'', '"', '\'', -1 },
};
/* z to m, half a key further; shift in the space before it, del after. */
static const kkey_t row3[ROW3_N] = {
    {  0,  5, K_SHIFT, 0, 0, 0, -1 },
    {  5,  9, K_CHAR, 'z', 'Z', '!', 19 }, {  9, 13, K_CHAR, 'x', 'X', '*', 20 },
    { 13, 17, K_CHAR, 'c', 'C', '(', 21 }, { 17, 21, K_CHAR, 'v', 'V', ')', 22 },
    { 21, 25, K_CHAR, 'b', 'B', '_', 23 }, { 25, 29, K_CHAR, 'n', 'N', '<', 24 },
    { 29, 33, K_CHAR, 'm', 'M', '>', 25 }, { 33, 37, K_CHAR, ',', '<', ',', -1 },
    { 37, 41, K_CHAR, '.', '>', '.', -1 }, { 41, 44, K_DEL, 0, 0, 0, -1 },
};

static const struct { const kkey_t *k; int n; } rows[KBD_ROWS] = {
    { row0, ROW0_N }, { row1, ROW1_N }, { row2, ROW2_N }, { row3, ROW3_N },
};

static int key_x(const kbd_t *k, int q)
{
    return k->x + (int)(((long)q * k->w) / QUARTERS);
}

/* ---- 9038: layouts ------------------------------------------------------ */

/* Each Latin layout's accent page, by slot: q..p, a..l, z..m. 0 keeps
 * the plain letter, so a word goes on without a page change. Lower case;
 * shift gives upper() of it. No euro: Ark12 has no glyph for it. */
static const uint16_t k_accents[KBD_LAYOUT_COUNT][26] = {
    [KBD_LAYOUT_ES] = { 0xE1, 0xE9, 0xED, 0xF3, 0xFA, 0xFC, 0xF1, 0xBF, 0xA1, 0xAA,     /* á é í ó ú ü ñ ¿ ¡ ª */
                        0xBA, 0xAB, 0xBB },                                             /* º « » */
    [KBD_LAYOUT_FR] = { 0xE0, 0xE2, 0xE6, 0xE7, 0xE9, 0xE8, 0xEA, 0xEB, 0xEE, 0xEF,     /* à â æ ç é è ê ë î ï */
                        0xF4, 0x153, 0xF9, 0xFB, 0xFC, 0xFF, 0xAB, 0xBB },              /* ô œ ù û ü ÿ « » */
    [KBD_LAYOUT_IT] = { 0xE0, 0xE8, 0xE9, 0xEC, 0xED, 0xEE, 0xF2, 0xF3, 0xF9, 0xFA,     /* à è é ì í î ò ó ù ú */
                        0xAB, 0xBB },                                                   /* « » */
    [KBD_LAYOUT_PT] = { 0xE1, 0xE2, 0xE3, 0xE0, 0xE7, 0xE9, 0xEA, 0xED, 0xF3, 0xF4,     /* á â ã à ç é ê í ó ô */
                        0xF5, 0xFA, 0xFC, 0xAA, 0xBA, 0xAB, 0xBB },                     /* õ ú ü ª º « » */
};

static bool latin_alt(uint8_t l)
{
    return l == KBD_LAYOUT_ES || l == KBD_LAYOUT_FR || l == KBD_LAYOUT_IT || l == KBD_LAYOUT_PT;
}

static bool has_alt(uint8_t l) { return latin_alt(l) || l == KBD_LAYOUT_JA; }

/* Latin-1's and the few others' capitals; anything else is itself. */
static int upper(int c)
{
    if (c >= 'a' && c <= 'z') return c - 32;
    if (c >= 0xE0 && c <= 0xFE && c != 0xF7) return c - 32;
    if (c == 0xFF) return 0x178;
    if (c == 0x153) return 0x152;
    return c;
}

uint8_t kbd_layout_for(const char *code)
{
    static const char *const k[KBD_LAYOUT_COUNT] = { "en", "es", "fr", "it", "pt", "ja", "zh" };
    if (!code) return KBD_LAYOUT_EN;
    for (int i = 1; i < KBD_LAYOUT_COUNT; i++)
        if (code[0] == k[i][0] && code[1] == k[i][1] && (code[2] == 0 || code[2] == '-' || code[2] == '_'))
            return (uint8_t)i;
    return KBD_LAYOUT_EN;
}

/* One code point as UTF-8 into out (5 bytes), its length. */
static int utf8(int c, char *out)
{
    int n;
    if (c < 0x80) { out[0] = (char)c; n = 1; }
    else if (c < 0x800) { out[0] = (char)(0xC0 | c >> 6); out[1] = (char)(0x80 | (c & 0x3F)); n = 2; }
    else if (c < 0x10000) {
        out[0] = (char)(0xE0 | c >> 12); out[1] = (char)(0x80 | ((c >> 6) & 0x3F));
        out[2] = (char)(0x80 | (c & 0x3F)); n = 3;
    } else {
        out[0] = (char)(0xF0 | c >> 18); out[1] = (char)(0x80 | ((c >> 12) & 0x3F));
        out[2] = (char)(0x80 | ((c >> 6) & 0x3F)); out[3] = (char)(0x80 | (c & 0x3F)); n = 4;
    }
    out[n] = 0;
    return n;
}

static bool is_letter(int c)
{
    return upper(c) != c;
}

/* What a key types now: a code point, 0 for nothing. */
static int typed(const kbd_t *k, const kkey_t *e)
{
    if (k->symbols) return (unsigned char)e->yc;
    int c = (unsigned char)e->c;
    if (k->alt && latin_alt(k->layout) && e->slot >= 0 && k_accents[k->layout][e->slot])
        c = k_accents[k->layout][e->slot];
    if (k->shift == KBD_SHIFT_ONCE) return e->slot >= 0 || c >= 0x80 ? upper(c) : (unsigned char)e->sc;
    if (k->shift == KBD_SHIFT_LOCK && is_letter(c)) return upper(c);
    return c;
}

/* The page key's label: where a tap goes. */
static const char *page_label(const kbd_t *k)
{
    if (k->layout == KBD_LAYOUT_JA)
        return k->symbols ? "ABC" : k->alt ? "\xE3\x81\x8B\xE3\x81\xAA" /* かな */ : "#+";
    if (latin_alt(k->layout))
        return k->symbols ? "ab" : k->alt ? "#+" : "\xC3\xA0\xC3\xA9";   /* àé */
    return k->symbols ? "ab" : "#+";
}

/* The page key's tap: letters, (accents,) symbols; ja: kana, symbols, ABC. */
static void next_page(kbd_t *k)
{
    if (!has_alt(k->layout)) { k->symbols = !k->symbols; k->alt = false; return; }
    if (k->layout == KBD_LAYOUT_JA) {
        if (!k->symbols && !k->alt) k->symbols = true;
        else if (k->symbols) { k->symbols = false; k->alt = true; }
        else k->alt = false;
        return;
    }
    if (!k->symbols && !k->alt) k->alt = true;
    else if (k->alt) { k->alt = false; k->symbols = true; }
    else k->symbols = false;
}

static void draw_key(const kbd_t *k, const kkey_t *e, int y)
{
    int x0 = key_x(k, e->q0), x1 = key_x(k, e->q1), w = x1 - x0, h = k->key_h;
    char buf[5] = { 0 };
    const char *label = buf;
    uint16_t bg = k->key;
    int scale = k->scale;
    switch (e->kind) {
    case K_CHAR: {
        const int c = typed(k, e);
        if (c) utf8(c, buf);
        break;
    }
    case K_SHIFT:
        label = k->shift == KBD_SHIFT_LOCK ? "SHIFT" : "shift";
        if (k->shift != KBD_SHIFT_OFF) bg = k->on;
        scale = scale > 1 ? scale - 1 : 1;
        break;
    case K_SYM:
        label = page_label(k);
        if (k->symbols || k->alt) bg = k->on;
        scale = scale > 1 ? scale - 1 : 1;
        break;
    case K_DEL:
        label = "del";
        scale = scale > 1 ? scale - 1 : 1;
        break;
    }
    gfx_fill_rect(x0 + 2, y + 2, w - 4, h - 4, bg);
    int tw = gfx_text_w(label, scale);
    gfx_draw_text(x0 + (w - tw) / 2, y + (h - GFX_GLYPH_H(scale)) / 2, label, scale, w,
                  k->text);
}

int kbd_h(const kbd_t *k)
{
    return KBD_ROWS * k->key_h;
}

void kbd_draw(const kbd_t *k)
{
    kbd_cands_draw(k);                  /* 9039: the strip above, if any */
    for (int r = 0; r < KBD_ROWS; r++)
        for (int i = 0; i < rows[r].n; i++)
            draw_key(k, &rows[r].k[i], k->y + r * k->key_h);
}

int kbd_hit(kbd_t *k, int tx, int ty)
{
    if (k->w < QUARTERS || k->key_h <= 0) return KBD_NONE;
    if (ty < k->y || ty >= k->y + kbd_h(k)) return KBD_NONE;
    int r = (ty - k->y) / k->key_h;
    for (int i = 0; i < rows[r].n; i++) {
        const kkey_t *e = &rows[r].k[i];
        if (tx < key_x(k, e->q0) || tx >= key_x(k, e->q1)) continue;
        switch (e->kind) {
        case K_SHIFT:
            k->shift = k->shift == KBD_SHIFT_OFF  ? KBD_SHIFT_ONCE
                     : k->shift == KBD_SHIFT_ONCE ? KBD_SHIFT_LOCK
                                                  : KBD_SHIFT_OFF;
            return KBD_STATE;
        case K_SYM:
            next_page(k);
            return KBD_STATE;
        case K_DEL:
            return KBD_DEL;
        default: {
            const int c = typed(k, e);
            if (!c) return KBD_NONE;
            if (k->shift == KBD_SHIFT_ONCE && !k->symbols) k->shift = KBD_SHIFT_OFF;
            return c;
        }
        }
    }
    return KBD_NONE;
}

void kbd_edit(char *text, size_t size, int key)
{
    size_t l = strlen(text);
    if (key == KBD_DEL) {
        /* a whole UTF-8 character: back over its continuation bytes */
        while (l > 0 && ((unsigned char)text[l - 1] & 0xC0) == 0x80) l--;
        if (l) l--;
        text[l] = 0;
    } else if (key > 0 && key <= 0x10FFFF) {
        char u[5];
        const int n = utf8(key, u);
        if (l + (size_t)n < size) memcpy(text + l, u, (size_t)n + 1);
    }
}

/* ---- 9038: romaji to kana ----------------------------------------------- */

/* Hepburn and kunrei, and the x/l small kana; hiragana. */
static const struct { char r[5]; char k[10]; } k_romaji[] = {
    {"a","あ"},{"i","い"},{"u","う"},{"e","え"},{"o","お"},
    {"ka","か"},{"ki","き"},{"ku","く"},{"ke","け"},{"ko","こ"},
    {"ga","が"},{"gi","ぎ"},{"gu","ぐ"},{"ge","げ"},{"go","ご"},
    {"sa","さ"},{"si","し"},{"shi","し"},{"su","す"},{"se","せ"},{"so","そ"},
    {"za","ざ"},{"zi","じ"},{"ji","じ"},{"zu","ず"},{"ze","ぜ"},{"zo","ぞ"},
    {"ta","た"},{"ti","ち"},{"chi","ち"},{"tu","つ"},{"tsu","つ"},{"te","て"},{"to","と"},
    {"da","だ"},{"di","ぢ"},{"du","づ"},{"de","で"},{"do","ど"},
    {"na","な"},{"ni","に"},{"nu","ぬ"},{"ne","ね"},{"no","の"},
    {"ha","は"},{"hi","ひ"},{"hu","ふ"},{"fu","ふ"},{"he","へ"},{"ho","ほ"},
    {"ba","ば"},{"bi","び"},{"bu","ぶ"},{"be","べ"},{"bo","ぼ"},
    {"pa","ぱ"},{"pi","ぴ"},{"pu","ぷ"},{"pe","ぺ"},{"po","ぽ"},
    {"ma","ま"},{"mi","み"},{"mu","む"},{"me","め"},{"mo","も"},
    {"ya","や"},{"yu","ゆ"},{"yo","よ"},{"ye","いぇ"},
    {"ra","ら"},{"ri","り"},{"ru","る"},{"re","れ"},{"ro","ろ"},
    {"wa","わ"},{"wi","うぃ"},{"we","うぇ"},{"wo","を"},
    {"fa","ふぁ"},{"fi","ふぃ"},{"fe","ふぇ"},{"fo","ふぉ"},
    {"va","ゔぁ"},{"vi","ゔぃ"},{"vu","ゔ"},{"ve","ゔぇ"},{"vo","ゔぉ"},
    {"je","じぇ"},{"che","ちぇ"},{"she","しぇ"},{"ti","ち"},
    {"kya","きゃ"},{"kyu","きゅ"},{"kyo","きょ"},{"gya","ぎゃ"},{"gyu","ぎゅ"},{"gyo","ぎょ"},
    {"sha","しゃ"},{"shu","しゅ"},{"sho","しょ"},{"sya","しゃ"},{"syu","しゅ"},{"syo","しょ"},
    {"ja","じゃ"},{"ju","じゅ"},{"jo","じょ"},{"jya","じゃ"},{"jyu","じゅ"},{"jyo","じょ"},
    {"zya","じゃ"},{"zyu","じゅ"},{"zyo","じょ"},
    {"cha","ちゃ"},{"chu","ちゅ"},{"cho","ちょ"},{"tya","ちゃ"},{"tyu","ちゅ"},{"tyo","ちょ"},
    {"cya","ちゃ"},{"cyu","ちゅ"},{"cyo","ちょ"},
    {"dya","ぢゃ"},{"dyu","ぢゅ"},{"dyo","ぢょ"},
    {"nya","にゃ"},{"nyu","にゅ"},{"nyo","にょ"},{"hya","ひゃ"},{"hyu","ひゅ"},{"hyo","ひょ"},
    {"bya","びゃ"},{"byu","びゅ"},{"byo","びょ"},{"pya","ぴゃ"},{"pyu","ぴゅ"},{"pyo","ぴょ"},
    {"mya","みゃ"},{"myu","みゅ"},{"myo","みょ"},{"rya","りゃ"},{"ryu","りゅ"},{"ryo","りょ"},
    {"xa","ぁ"},{"xi","ぃ"},{"xu","ぅ"},{"xe","ぇ"},{"xo","ぉ"},
    {"la","ぁ"},{"li","ぃ"},{"lu","ぅ"},{"le","ぇ"},{"lo","ぉ"},
    {"xya","ゃ"},{"xyu","ゅ"},{"xyo","ょ"},{"lya","ゃ"},{"lyu","ゅ"},{"lyo","ょ"},
    {"xtu","っ"},{"xtsu","っ"},{"ltu","っ"},{"ltsu","っ"},{"xwa","ゎ"},{"lwa","ゎ"},
    {"nn","ん"},{"n'","ん"},
};

static int lower_a(int c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }
static bool vowel(int c) { c = lower_a(c); return c == 'a' || c == 'i' || c == 'u' || c == 'e' || c == 'o'; }
static bool romaji_ch(int c) { return (lower_a(c) >= 'a' && lower_a(c) <= 'z') || c == '\''; }

/* Hiragana's UTF-8 to katakana's: U+3041..3096 are U+30A1..30F6. */
static void append_kana(char *out, size_t *o, size_t cap, const char *kana, bool kata)
{
    for (const unsigned char *p = (const unsigned char *)kana; *p;) {
        int c = p[0], n = 1;
        if (c >= 0xE0) { c = (p[0] & 0x0F) << 12 | (p[1] & 0x3F) << 6 | (p[2] & 0x3F); n = 3; }
        if (kata && c >= 0x3041 && c <= 0x3096) c += 0x60;
        char u[5];
        const int m = utf8(c, u);
        if (*o + (size_t)m < cap) { memcpy(out + *o, u, (size_t)m); *o += (size_t)m; }
        p += n;
    }
    out[*o] = 0;
}

/* The longest romaji that starts r (case ignored), its length; 0 none.
 * *more: r itself is the start of a longer one (wait for the next key). */
static int match(const char *r, size_t rl, const char **kana, bool *more)
{
    int best = 0;
    *more = false;
    for (size_t i = 0; i < sizeof k_romaji / sizeof k_romaji[0]; i++) {
        const char *t = k_romaji[i].r;
        const size_t tl = strlen(t);
        size_t j = 0;
        while (j < tl && j < rl && lower_a((unsigned char)r[j]) == t[j]) j++;
        if (j == tl && (int)tl > best) { best = (int)tl; *kana = k_romaji[i].k; }
        else if (j == rl && rl < tl) *more = true;
    }
    return best;
}

/* The ASCII letters at the end of text, as kana where they make it. */
static void romaji(char *text, size_t size)
{
    size_t l = strlen(text), s = l;
    while (s > 0 && l - s < 8 && romaji_ch((unsigned char)text[s - 1])) s--;
    if (s == l) return;
    char out[64];
    size_t o = 0;
    out[0] = 0;
    const char *r = text + s;
    size_t rl = l - s;
    while (rl) {
        const bool kata = r[0] >= 'A' && r[0] <= 'Z';
        const int c0 = lower_a((unsigned char)r[0]), c1 = rl > 1 ? lower_a((unsigned char)r[1]) : 0;
        const char *kana = NULL;
        bool more;
        /* n before a consonant other than y: ん, the consonant left */
        if (c0 == 'n' && c1 && c1 != 'n' && c1 != 'y' && c1 != '\'' && !vowel(c1)) {
            append_kana(out, &o, sizeof out, "ん", kata);
            r++; rl--;
            continue;
        }
        /* a doubled consonant, or t before ch: っ, the rest left */
        if (c1 && ((c0 == c1 && c0 != 'n' && !vowel(c0) && c0 != '\'') ||
                   (c0 == 't' && c1 == 'c' && rl > 2 && lower_a((unsigned char)r[2]) == 'h'))) {
            append_kana(out, &o, sizeof out, "っ", kata);
            r++; rl--;
            continue;
        }
        const int m = match(r, rl, &kana, &more);
        if (m && !(more && (size_t)m == rl && c0 == 'n')) {
            append_kana(out, &o, sizeof out, kana, kata);
            r += m; rl -= (size_t)m;
            continue;
        }
        if (more) break;                    /* the rest is a start: wait */
        if (o + 1 < sizeof out) { out[o++] = r[0]; out[o] = 0; }   /* not romaji: as typed */
        r++; rl--;
    }
    /* out, then what is waiting */
    if (s + o + rl < size) {
        memmove(text + s + o, r, rl + 1);
        memcpy(text + s, out, o);
    }
}

void kbd_type(const kbd_t *k, char *text, size_t size, int key)
{
    const bool kana = k->layout == KBD_LAYOUT_JA && !k->alt && !k->symbols;
    if (kana && key == '-') key = 0x30FC;   /* ー */
    kbd_edit(text, size, key);
    if (kana && key > 0 && romaji_ch(key)) romaji(text, size);
    if (k->cands) kbd_cands_update(k, text);   /* 9039 */
}
