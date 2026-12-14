#!/usr/bin/env python3
"""
gen_ime.py -- the keyboard's conversion tables (9039): a reading to the
words it can be written as, for Japanese (kana to kanji) and Chinese
(pinyin to hanzi), as files for the SD card, released beside the fonts.

    gen_ime.py MOZC_DICTIONARY_OSS CEDICT_GZ JIEBA_DICT [OUT]

    MOZC_DICTIONARY_OSS  google/mozc's src/data/dictionary_oss directory
                         (dictionary00-09.txt, id.def, README.txt), and
                         its repository's LICENSE one level above src/
    CEDICT_GZ            cedict_1_0_ts_utf-8_mdbg.txt.gz (CC-CEDICT)
    JIEBA_DICT           jieba's jieba/dict.txt, for the words' frequency
    OUT                  default: the component's ime/ directory

None of the sources is committed; the files it writes are, as the fonts
are (fonts/psf), and bump-version.yml attaches them to the release.

Writes, into OUT:

    ime-ja.txt   kana reading -> kanji words, Mozc's open dictionary
    ime-zh.txt   toneless pinyin -> simplified words, CC-CEDICT, in
                 jieba's order of frequency
    SHA256SUMS, LICENSE-mozc, LICENSE-CC-BY-SA, LICENSE-jieba
    ../include/kbd_imefiles.h   names, sizes and hashes, for an app

The format, both files: UTF-8 lines sorted by their key's bytes, so a
reader finds a key by binary search over the file without an index:

    key TAB word TAB word ... LF

best first, at most CANDS words. Japanese keys are hiragana; Chinese keys
are pinyin in a-z with the tones dropped, u: as v ("nv"), syllables run
together ("zhongwen").

What is kept, for size (a few MB, not Mozc's 30):

  ja  Mozc's entries whose cost is under 7000, and proper nouns' under
      5000 (place and family names: 東京, 鈴木; not every name in Japan);
      not the reading itself or its katakana, nor words with Latin
      letters or digits (高2, TOKYO), which the keyboard types already;
      not the SPELLING_CORRECTION lines. Best is lowest cost.
  zh  every CC-CEDICT word whose pinyin is letters, its simplified form;
      best is jieba's highest count, a word it does not count last.
"""
import collections
import glob
import gzip
import hashlib
import os
import re
import shutil
import sys

CANDS = 24
JA_COST = 7000
JA_PROPER_COST = 5000

HERE = os.path.dirname(os.path.abspath(__file__))
COMP = os.path.dirname(HERE)


def kata(s):
    return ''.join(chr(ord(c) + 0x60) if 0x3041 <= ord(c) <= 0x3096 else c for c in s)


def write_table(path, best, order):
    """best: key -> {word: score}; order: a word's sort key (lower first)."""
    lines = []
    for key, words in best.items():
        ws = [w for w, _ in sorted(words.items(), key=order)][:CANDS]
        if not ws:
            continue
        for w in ws:
            assert '\t' not in w and '\n' not in w, w
        lines.append((key.encode(), (key + '\t' + '\t'.join(ws) + '\n').encode()))
    lines.sort()
    with open(path, 'wb') as f:
        for _, l in lines:
            f.write(l)
    return len(lines)


def japanese(src, out):
    ids = {}
    for line in open(os.path.join(src, 'id.def'), encoding='utf-8'):
        i, name = line.split(' ', 1)
        ids[int(i)] = name.strip()
    best = collections.defaultdict(dict)
    for fn in sorted(glob.glob(os.path.join(src, 'dictionary0*.txt'))):
        for line in open(fn, encoding='utf-8'):
            p = line.rstrip('\n').split('\t')
            if len(p) != 5:                     # SPELLING_CORRECTION and the like
                continue
            reading, lid, cost, word = p[0], int(p[1]), int(p[3]), p[4]
            proper = '固有名詞' in ids.get(lid, '')
            if cost >= (JA_PROPER_COST if proper else JA_COST):
                continue
            if word == reading or word == kata(reading):
                continue
            if re.search(r'[0-9A-Za-z\uFF10-\uFF19\uFF21-\uFF3A\uFF41-\uFF5A]', word):
                continue                        # 高2, TOKYO: the keyboard types those
            if word not in best[reading] or best[reading][word] > cost:
                best[reading][word] = cost
    return write_table(os.path.join(out, 'ime-ja.txt'), best, lambda x: (x[1], x[0]))


def chinese(cedict, jieba, out):
    freq = {}
    for line in open(jieba, encoding='utf-8'):
        p = line.split()
        if len(p) >= 2:
            freq[p[0]] = max(freq.get(p[0], 0), int(p[1]))
    best = collections.defaultdict(dict)
    for line in gzip.open(cedict, 'rt', encoding='utf-8'):
        if line.startswith('#'):
            continue
        m = re.match(r'(\S+) (\S+) \[([^\]]*)\] ', line)
        if not m:
            continue
        simp, py = m.group(2), m.group(3)
        key = re.sub(r'[1-5]', '', py.lower().replace('u:', 'v')).replace(' ', '')
        if not re.fullmatch(r'[a-z]+', key):
            continue
        f = freq.get(simp, 0)
        if simp not in best[key] or best[key][simp] < f:
            best[key][simp] = f
    return write_table(os.path.join(out, 'ime-zh.txt'), best, lambda x: (-x[1], len(x[0]), x[0]))


def cedict_header(cedict):
    head = []
    for line in gzip.open(cedict, 'rt', encoding='utf-8'):
        if not line.startswith('#'):
            break
        head.append(line[1:].lstrip(' ').rstrip('\n'))
    return '\n'.join(head)


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    mozc, cedict, jieba = sys.argv[1:4]
    out = sys.argv[4] if len(sys.argv) > 4 else os.path.join(COMP, 'ime')
    os.makedirs(out, exist_ok=True)

    nja = japanese(mozc, out)
    nzh = chinese(cedict, jieba, out)

    # licences, to travel with the files
    mozc_licence = os.path.join(mozc, '..', '..', '..', 'LICENSE')
    with open(os.path.join(out, 'LICENSE-mozc'), 'w', encoding='utf-8') as f:
        f.write('ime-ja.txt is drawn from Mozc\'s open dictionary\n'
                '(https://github.com/google/mozc, src/data/dictionary_oss).\n\n'
                '== Mozc ==\n\n')
        f.write(open(mozc_licence, encoding='utf-8').read())
        f.write('\n== src/data/dictionary_oss/README.txt: IPAdic, ICOT, Okinawa dictionary ==\n\n')
        f.write(open(os.path.join(mozc, 'README.txt'), encoding='utf-8').read())
    with open(os.path.join(out, 'LICENSE-CC-BY-SA'), 'w', encoding='utf-8') as f:
        f.write('ime-zh.txt is drawn from CC-CEDICT, and is shared under the same\n'
                'licence, CC BY-SA 4.0. Changes: only the simplified headwords and their\n'
                'pinyin are kept, the tones dropped, the words grouped by pinyin and\n'
                'ordered by jieba\'s frequencies (LICENSE-jieba). CC-CEDICT\'s header:\n\n')
        f.write(cedict_header(cedict))
        f.write('\n\n== Creative Commons Attribution-ShareAlike 4.0 International ==\n\n')
        f.write(open(os.path.join(HERE, 'CC-BY-SA-4.0.txt'), encoding='utf-8').read())
    with open(os.path.join(out, 'LICENSE-jieba'), 'w', encoding='utf-8') as f:
        f.write('ime-zh.txt\'s order is jieba\'s word frequencies (jieba/dict.txt,\n'
                'https://github.com/fxsjy/jieba).\n\n')
        f.write(open(os.path.join(HERE, 'jieba-LICENSE'), encoding='utf-8').read())

    files = [('ime-ja.txt', 'LICENSE-mozc', 'Mozc: kana to kanji, %d readings' % nja),
             ('ime-zh.txt', 'LICENSE-CC-BY-SA', 'CC-CEDICT: pinyin to hanzi, %d readings' % nzh)]
    sums = []
    rows = []
    for name, lic, note in files:
        data = open(os.path.join(out, name), 'rb').read()
        h = hashlib.sha256(data).digest()
        sums.append('%s  %s\n' % (h.hex(), name))
        hexes = ', '.join('0x%02x' % b for b in h)
        rows.append('    { "%s", %du, "%s",  /* %s */\n      { %s } },\n'
                    % (name, len(data), lic, note, hexes))
        print('%s: %d bytes, %s' % (name, len(data), note))
    open(os.path.join(out, 'SHA256SUMS'), 'w').write(''.join(sums))

    hdr = os.path.join(COMP, 'include', 'kbd_imefiles.h')
    with open(hdr, 'w', encoding='utf-8') as f:
        f.write('''/*
 * kbd_imefiles.h -- the conversion tables kbd_cands reads, by name, with
 * each one's size and sha256, so an app can fetch and check them. 9039.
 *
 * GENERATED by tools/gen_ime.py; do not edit. The files are ime/ in this
 * component, and each release's assets, as the fonts are: an app downloads
 * KBD_IME_URL_BASE KBD_IME_TAG "/" name, beside gfx_fontfiles.h's files.
 *
 * Licences: ime-ja.txt is Mozc's open dictionary (BSD-3-Clause, with
 * IPAdic's and ICOT's terms; LICENSE-mozc); ime-zh.txt is CC-CEDICT's
 * (CC BY-SA 4.0, LICENSE-CC-BY-SA) in jieba's order (MIT, LICENSE-jieba).
 * The licence named beside each must travel with it. This header is MIT.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdint.h>

#define KBD_IME_URL_BASE "https://github.com/Sudrien/feckless-libs-for-m5tab5/releases/download/"
#define KBD_IME_FILES    %d

typedef struct {
    const char *name;
    uint32_t size;
    const char *licence;    /* the file beside it that must travel with it */
    uint8_t sha256[32];
} kbd_ime_file_t;

/* static: data an app compiles in, not an ABI symbol. [0] Japanese, [1]
 * Chinese. */
static const kbd_ime_file_t kbd_ime_files[KBD_IME_FILES] = {
%s};

static const char *const kbd_ime_licences[] = { "LICENSE-mozc", "LICENSE-CC-BY-SA", "LICENSE-jieba" };
#define KBD_IME_LICENCES 3
''' % (len(files), ''.join(rows)))
    print('wrote', hdr)


if __name__ == '__main__':
    main()
