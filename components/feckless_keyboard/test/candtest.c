/* SPDX-License-Identifier: MIT
 *
 * candtest (9039): the candidate strip and the tables' binary search.
 *
 *   - kbd_ime_lookup() over the real ime/ files: a sample of their lines
 *     (every 97th, and the first and last) each found as itself, keys
 *     that are not there not found, and a small table of keys that are
 *     starts of each other;
 *   - typing romaji or pinyin through kbd_type() with a strip: the
 *     candidates for the tail, the longest start of it when the whole is
 *     not a reading, katakana last for Japanese;
 *   - drawing and tapping agree: a tap on each drawn candidate puts that
 *     candidate in the text; ">" and "<" page and come back;
 *   - a text too full for a candidate is left as it was.
 *
 * The gfx calls are recorded, as kbdtest.c's are.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "feckless_keyboard.h"
#include "gfx.h"

/* ---- recorded gfx ------------------------------------------------------- */

typedef struct { int x, y; char s[128]; } text_t;
static text_t texts[512];
static int ntexts;

void gfx_fill_rect(int x, int y, int w, int h, uint16_t c) { (void)x; (void)y; (void)w; (void)h; (void)c; }

void gfx_draw_text(int x, int y, const char *s, int scale, int max_w, uint16_t c)
{
    (void)scale; (void)max_w; (void)c;
    if (ntexts < 512) {
        texts[ntexts].x = x;
        texts[ntexts].y = y;
        snprintf(texts[ntexts].s, sizeof texts[ntexts].s, "%s", s);
        ntexts++;
    }
}

/* a character a cell: CJK twice a Latin one, as the fonts have them */
int gfx_text_w(const char *s, int scale)
{
    int w = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p; p++) {
        if ((*p & 0xC0) == 0x80) continue;
        w += *p >= 0xE0 ? 2 * GFX_GLYPH_W(scale) : GFX_GLYPH_W(scale);
    }
    return w;
}

static int failures;
#define CHECK(cond, ...) do { if (!(cond)) { failures++; printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                              printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- the tables ---------------------------------------------------------- */

typedef struct { FILE *f; long size; } table_t;

static int lookup(void *ctx, const char *key, char *out, size_t cap)
{
    table_t *t = ctx;
    return kbd_ime_lookup(t->f, t->size, key, out, cap);
}

static table_t open_table(const char *path)
{
    table_t t = { fopen(path, "rb"), 0 };
    if (t.f) {
        fseek(t.f, 0, SEEK_END);
        t.size = ftell(t.f);
    }
    return t;
}

static void test_table(const char *path)
{
    table_t t = open_table(path);
    CHECK(t.f != NULL, "open %s", path);
    if (!t.f) return;
    rewind(t.f);
    static char line[8192], out[KBD_CANDS_TEXT * 4];
    long n = 0, found = 0, last_pos = 0;
    char last[8192] = "";
    while (fgets(line, sizeof line, t.f)) {
        const long here = ftell(t.f);
        line[strcspn(line, "\n")] = 0;
        if (n == 0 || n % 97 == 0) {
            char key[512];
            snprintf(key, sizeof key, "%.*s", (int)strcspn(line, "\t"), line);
            const int c = kbd_ime_lookup(t.f, t.size, key, out, sizeof out);
            const char *want = line + strlen(key) + 1;
            CHECK(c > 0 && !strcmp(out, want), "%s: \"%s\": %d \"%.40s\"", path, key, c, out);
            found += c > 0;
            fseek(t.f, here, SEEK_SET);
        }
        snprintf(last, sizeof last, "%s", line);
        last_pos = here;
        n++;
    }
    (void)last_pos;
    char key[512];
    snprintf(key, sizeof key, "%.*s", (int)strcspn(last, "\t"), last);
    CHECK(kbd_ime_lookup(t.f, t.size, key, out, sizeof out) > 0 && !strcmp(out, last + strlen(key) + 1),
          "the last line, \"%s\"", key);
    CHECK(kbd_ime_lookup(t.f, t.size, "", out, sizeof out) == 0, "an empty key");
    CHECK(kbd_ime_lookup(t.f, t.size, "\x01", out, sizeof out) == 0, "before the first");
    CHECK(kbd_ime_lookup(t.f, t.size, "\xF4\x8F\xBF\xBF", out, sizeof out) == 0, "after the last");
    printf("  %s: %ld lines, %ld of the sample found as themselves\n", path, n, found);
    fclose(t.f);
}

/* keys that start each other, and a small cap */
static void test_small(void)
{
    const char *path = "cand_small.txt";
    FILE *f = fopen(path, "wb");
    fputs("a\tA\nab\tAB\tAb\nabc\tABC\nb\tB1\tB2\tB3\n", f);
    fclose(f);
    table_t t = open_table(path);
    char out[64];
    CHECK(kbd_ime_lookup(t.f, t.size, "a", out, sizeof out) == 1 && !strcmp(out, "A"), "a: %s", out);
    CHECK(kbd_ime_lookup(t.f, t.size, "ab", out, sizeof out) == 2 && !strcmp(out, "AB\tAb"), "ab: %s", out);
    CHECK(kbd_ime_lookup(t.f, t.size, "abc", out, sizeof out) == 1, "abc");
    CHECK(kbd_ime_lookup(t.f, t.size, "abd", out, sizeof out) == 0, "abd");
    CHECK(kbd_ime_lookup(t.f, t.size, "c", out, sizeof out) == 0, "c");
    CHECK(kbd_ime_lookup(t.f, t.size, "b", out, 6) == 2 && !strcmp(out, "B1\tB2"), "b, cut whole: %s", out);
    fclose(t.f);
    remove(path);
}

/* ---- the strip ----------------------------------------------------------- */

static kbd_cands_t cands;

static kbd_t keyboard(uint8_t layout, table_t *t)
{
    memset(&cands, 0, sizeof cands);
    cands.lookup = lookup;
    cands.ctx = t;
    cands.h = 64;
    return (kbd_t){ .x = 0, .y = 840, .w = 720, .key_h = 88, .scale = 2, .key = 1, .text = 2, .on = 3,
                    .layout = layout, .cands = &cands };
}

static void type(kbd_t *k, char *t, size_t n, const char *keys)
{
    for (const char *p = keys; *p; p++) kbd_type(k, t, n, *p == '<' ? KBD_DEL : (unsigned char)*p);
}

static int find_drawn(const kbd_t *k, const char *label, int *x)
{
    ntexts = 0;
    kbd_cands_draw(k);
    for (int i = 0; i < ntexts; i++)
        if (!strcmp(texts[i].s, label)) {
            *x = texts[i].x + gfx_text_w(label, k->scale) / 2;
            return 1;
        }
    return 0;
}

static void test_strip(table_t *ja, table_t *zh)
{
    char t[64] = "";
    kbd_t k = keyboard(KBD_LAYOUT_JA, ja);
    type(&k, t, sizeof t, "nihongo");
    CHECK(!strcmp(t, "にほんご"), "typed %s", t);
    size_t l = 0;
    CHECK(cands.n >= 2 && !strncmp(cands.list, "日本語", strlen("日本語")), "にほんご: %d %s", cands.n, cands.list);
    l = strlen(cands.list);
    CHECK(l > 0 && strstr(cands.list, "ニホンゴ") != NULL, "katakana last: %s", cands.list);
    type(&k, t, sizeof t, "wo");
    CHECK(!strcmp(t, "にほんごを"), "typed %s", t);
    CHECK(cands.from == 0 && cands.len == strlen("にほんご") && !strncmp(cands.list, "日本語", 9),
          "the longest start: %u %u %s", cands.from, cands.len, cands.list);
    int x;
    CHECK(find_drawn(&k, "日本語", &x), "日本語 drawn");
    CHECK(kbd_cands_tap(&k, t, sizeof t, x, k.y - 10), "a tap on the strip");
    CHECK(!strcmp(t, "日本語を"), "picked: %s", t);
    CHECK(cands.from == strlen("日本語") && cands.len == 3, "を next: %u %u", cands.from, cands.len);
    CHECK(!kbd_cands_tap(&k, t, sizeof t, 10, k.y + 10), "a tap on the keys is not the strip's");

    /* every drawn candidate taps itself in */
    for (int round = 0; round < 3; round++) {
        char u[64] = "";
        k = keyboard(KBD_LAYOUT_JA, ja);
        type(&k, u, sizeof u, "kanji");
        ntexts = 0;
        kbd_cands_draw(&k);
        const int nt = ntexts;
        text_t seen[64];
        memcpy(seen, texts, sizeof seen);
        int checked = 0;
        for (int i = 0; i < nt && i < 64; i++) {
            if (!strcmp(seen[i].s, "<") || !strcmp(seen[i].s, ">")) continue;
            char v[64] = "";
            kbd_t k2 = keyboard(KBD_LAYOUT_JA, ja);
            type(&k2, v, sizeof v, "kanji");
            for (int p = 0; p < round; p++) {
                int ax;
                if (find_drawn(&k2, ">", &ax)) kbd_cands_tap(&k2, v, sizeof v, ax, k2.y - 10);
            }
            if (round) {
                ntexts = 0;
                kbd_cands_draw(&k2);
                memcpy(seen, texts, sizeof seen);
                if (i >= ntexts) break;
                if (!strcmp(seen[i].s, "<") || !strcmp(seen[i].s, ">")) continue;
            }
            const int cx = seen[i].x + gfx_text_w(seen[i].s, k2.scale) / 2;
            kbd_cands_tap(&k2, v, sizeof v, cx, k2.y - 30);
            CHECK(!strcmp(v, seen[i].s), "page %d, \"%s\" tapped: %s", round, seen[i].s, v);
            checked++;
        }
        CHECK(checked > 0, "page %d: none checked", round);
        printf("  かんじ, page %d: %d candidates tap themselves in\n", round, checked);
        (void)u;
    }

    /* paging: > then < comes back */
    char u[64] = "";
    k = keyboard(KBD_LAYOUT_JA, ja);
    type(&k, u, sizeof u, "kou");
    CHECK(cands.n > 8, "こう has many: %d", cands.n);
    int ax;
    CHECK(find_drawn(&k, ">", &ax), "> drawn");
    const int first0 = cands.first;
    kbd_cands_tap(&k, u, sizeof u, ax, k.y - 10);
    CHECK(cands.first > first0, "> paged to %d", cands.first);
    CHECK(find_drawn(&k, "<", &ax), "< drawn");
    kbd_cands_tap(&k, u, sizeof u, ax, k.y - 10);
    CHECK(cands.first == first0, "< back to %d: %d", first0, cands.first);

    /* no room: the text as it was */
    char small[13] = "";
    k = keyboard(KBD_LAYOUT_JA, ja);
    type(&k, small, sizeof small, "aaaka");         /* あああか: 12 bytes */
    const int n = cands.n;
    CHECK(n > 0, "あああか: %d", n);
    char before[13];
    memcpy(before, small, sizeof small);
    for (int i = 0; i < n; i++) {
        size_t cl = 0;
        const char *p = cands.list;
        for (int j = 0; j < i; j++) p = strchr(p, '\t') + 1;
        cl = strcspn(p, "\t");
        if (cl > cands.len + (sizeof small - 1 - strlen(small))) {
            char w[64];
            snprintf(w, sizeof w, "%.*s", (int)cl, p);
            if (find_drawn(&k, w, &ax)) {
                kbd_cands_tap(&k, small, sizeof small, ax, k.y - 10);
                CHECK(!strcmp(small, before), "too long \"%s\": %s", w, small);
                break;
            }
        }
    }

    /* the ABC page and other layouts: no strip */
    k = keyboard(KBD_LAYOUT_JA, ja);
    k.alt = true;
    char a[16] = "";
    type(&k, a, sizeof a, "ka");
    CHECK(cands.n == 0, "ABC: none");
    k = keyboard(KBD_LAYOUT_FR, ja);
    char fr[16] = "";
    type(&k, fr, sizeof fr, "ka");
    CHECK(cands.n == 0, "fr: none");
    k = keyboard(KBD_LAYOUT_JA, ja);
    char kk[16] = "";
    type(&k, kk, sizeof kk, "k");
    CHECK(cands.n == 0, "a romaji waiting: none");

    /* Chinese */
    k = keyboard(KBD_LAYOUT_ZH, zh);
    char z[32] = "";
    type(&k, z, sizeof z, "nihao");
    CHECK(!strncmp(cands.list, "你好", strlen("你好")), "nihao: %s", cands.list);
    CHECK(find_drawn(&k, "你好", &ax) && kbd_cands_tap(&k, z, sizeof z, ax, k.y - 10) && !strcmp(z, "你好"),
          "你好: %s", z);
    type(&k, z, sizeof z, "zhongwenx");
    CHECK(cands.len == strlen("zhongwen") && !strncmp(cands.list, "中文", strlen("中文")),
          "zhongwenx: the longest start %u %s", cands.len, cands.list);
    type(&k, z, sizeof z, "<<<<<<<<<");
    CHECK(!strcmp(z, "你好") && cands.n == 0, "deleted back: %s %d", z, cands.n);
}

int main(int argc, char **argv)
{
    const char *ja = argc > 1 ? argv[1] : "../ime/ime-ja.txt";
    const char *zh = argc > 2 ? argv[2] : "../ime/ime-zh.txt";
    test_small();
    test_table(ja);
    test_table(zh);
    table_t tja = open_table(ja), tzh = open_table(zh);
    if (tja.f && tzh.f) test_strip(&tja, &tzh);
    if (failures) {
        printf("candtest: %d failed\n", failures);
        return 1;
    }
    printf("candtest: all passed\n");
    return 0;
}
