# The keyboard's conversion tables (9039)

What the candidate strip offers for a reading: kana to kanji, pinyin to
hanzi. Made by `../tools/gen_ime.py` from sources it does not commit;
released as assets beside the fonts (`bump-version.yml`), and named with
their sizes and hashes in `../include/kbd_imefiles.h`, so an app downloads
and checks them as it does the fonts.

| File | From | Licence (travels with it) |
|---|---|---|
| `ime-ja.txt` | Mozc's open dictionary, google/mozc `src/data/dictionary_oss` | BSD-3-Clause, IPAdic's and ICOT's terms, Okinawa dictionary public domain: `LICENSE-mozc` |
| `ime-zh.txt` | CC-CEDICT (2023-11-07, as pycccedict 1.2.0 ships it), in jieba 0.42.1's word frequencies | CC BY-SA 4.0: `LICENSE-CC-BY-SA`; jieba MIT: `LICENSE-jieba` |

Format: UTF-8 lines `key TAB word TAB word ... LF`, sorted by the key's
bytes, best word first, at most 24. Japanese keys are hiragana; Chinese
keys are toneless pinyin in a-z, ü as v, syllables run together.
`kbd_ime_lookup()` finds a key by binary search over the file.

To make them again:

    git clone --depth 1 --filter=blob:none --sparse https://github.com/google/mozc
    (cd mozc && git sparse-checkout set src/data/dictionary_oss LICENSE)
    pip download --no-deps pycccedict jieba    # unpack both
    tools/gen_ime.py mozc/src/data/dictionary_oss \
        pycccedict/data/cedict_1_0_ts_utf-8_mdbg.txt.gz jieba/dict.txt
