#!/usr/bin/env python3
"""
gen_psfu.py -- the fonts as PSF2 files for the SD card, one per source
font and cell width, and the small built-in table that draws until they
are loaded (CONFIG_FECKLESS_GFX_FONT_FILES).

Reads the committed tables, never the fonts' sources: fonts/ark12/ark12.c
(gen_ark12.py's output, Ark Pixel with Galmuri11's Hangul and the glyphs
drawn here) and fonts/arabixel/arabixel_tab.c (gen_arabixel.py's). So run
it after either of those, and its output is what they hold, byte for byte.
The two Fusion Pixel files are gen_fusion.py's, already in fonts/psf/:
this lists them, first, and copies their licences.

Writes, into fonts/psf/:

    (fusion12-half.psfu   Fusion Pixel 12px, 6x12              OFL-1.1, gen_fusion.py)
    (fusion12-full.psfu   Fusion Pixel 12px, 12x12             OFL-1.1, gen_fusion.py)
    supplement-half.psfu  drawn here: ipa12.py's IPA, 6x12     OFL-1.1
    supplement-full.psfu  drawn here: U+E000 3/2, 12x12        OFL-1.1
    arabixel.psfu         Arabixel Basic, 12x12, own advances  CC BY 4.0
    SHA256SUMS            what sha256sum -c reads
    LICENSE-OFL, LICENSE-OFL-fusion, LICENSE-OFL-ark, LICENSE-OFL-cubic11,
    LICENSE-OFL-galmuri, LICENSE-CC-BY   copied, to travel with them
    ../../include/gfx_fontfiles.h   names, sizes and hashes, for an app

and fonts/ark12_min/ark12.{c,h}: the built-in subset, in ark12's own
format, so ark12_glyph() and the ABI's ark12_* tables are what they were,
only smaller.

The supplement is OFL and not MIT although ipa12.py and the 3/2 are this
project's: they are turned, mirrored and copied Ark glyphs and Ark
strokes, which makes them a Modified Version of Ark like the rest.

PSF2 (the Linux console font format, kbd's psf2 spec): a 32-byte header,
glyphs of `height` rows of ceil(width / 8) bytes, the leftmost pixel in a
byte's top bit, then the Unicode table -- per glyph its codepoints in
UTF-8, ended by 0xFF. One width a file, which is why there are two files
where a source has two widths.

arabixel.psfu has one thing the format leaves room for and no other
reader uses: headersize is 32 plus an extension, before the glyphs, of

    "FKAD"  u32 count  count x u8 advance  (padded to 4)

Arabic joins, so each glyph advances by its own width with no column
after it; that is the advance. A reader that does not know the block
skips it, because headersize says where the glyphs start.

Requires only the standard library.

SPDX-License-Identifier: MIT
"""

import hashlib
import os
import re
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True

import gen_ark12 as ark  # noqa: E402
import ipa12  # noqa: E402

COMP = os.path.join(HERE, "..")
ARK12_C = os.path.join(COMP, "fonts", "ark12", "ark12.c")
ARABIXEL_C = os.path.join(COMP, "fonts", "arabixel", "arabixel_tab.c")
PSF_DIR = os.path.join(COMP, "fonts", "psf")
MIN_DIR = os.path.join(COMP, "fonts", "ark12_min")
HEADER_OUT = os.path.join(COMP, "include", "gfx_fontfiles.h")

H = 12
PSF2_MAGIC = 0x864AB572
PSF2_HAS_UNICODE = 0x01
FKAD = b"FKAD"

# What the built-in table draws: the default range. Latin through
# Extended-A, the punctuation a title or the player's own labels use
# (dashes, quotes, bullet, ellipsis, per mille, primes, guillemets), the
# vulgar fractions, and U+E000, which the player's Fx sheet shows. A
# codepoint outside it, drawn while the files are not loaded, is what
# gfx_font_wanted() reports.
MIN_RANGES = [
    (0x0020, 0x007E),
    (0x00A0, 0x017F),
    (0x2010, 0x2027),
    (0x2030, 0x203A),
    (0x2150, 0x215F),
    (0xE000, 0xE000),
]

# Load order, which is also priority: where two files have one
# codepoint, the earlier one draws it. Ark first, as ark12.c had it.
# Fusion Pixel (gen_fusion.py) first: Ark Pixel with Cubic 11's and
# Galmuri's glyphs where Ark has none, so it is everything ark12-half,
# ark12-full and galmuri11-full were, and more.
FILES = [
    # name, cell width, licence file, what it is
    ("fusion12-half.psfu", 6, "LICENSE-OFL-fusion", "Fusion Pixel 12px, halfwidth"),
    ("fusion12-full.psfu", 12, "LICENSE-OFL-fusion", "Fusion Pixel 12px, fullwidth"),
    ("supplement-half.psfu", 6, "LICENSE-OFL", "drawn here: IPA"),
    ("supplement-full.psfu", 12, "LICENSE-OFL", "drawn here: 3/2"),
    ("arabixel.psfu", 12, "LICENSE-CC-BY", "Arabixel Basic"),
]


def is_supplement(cp: int) -> bool:
    return (cp == ark.PUA_THREE_HALVES or cp in ipa12.DRAWN or cp in ipa12.COPIED
            or cp in ipa12.TURNED or cp in ipa12.MIRRORED)


def is_galmuri(cp: int) -> bool:
    return any(lo <= cp <= hi for lo, hi in ark.GALMURI_RANGES)


def psf2(glyphs: list[tuple[int, list[int]]], width: int,
         advances: list[int] | None = None) -> bytes:
    """`glyphs` as (codepoint, rows), rows with bit 0 leftmost."""
    rb = (width + 7) // 8
    ext = b""
    if advances is not None:
        ext = FKAD + struct.pack("<I", len(advances)) + bytes(advances)
        ext += b"\0" * (-len(ext) % 4)
    hdr = struct.pack("<8I", PSF2_MAGIC, 0, 32 + len(ext), PSF2_HAS_UNICODE,
                      len(glyphs), H * rb, H, width)
    bitmaps = bytearray()
    uni = bytearray()
    for cp, rows in glyphs:
        for r in rows:
            if r >> width:
                sys.exit(f"U+{cp:04X}: a row wider than {width}")
            v = 0
            for x in range(width):          # bit 0 leftmost -> MSB leftmost
                if r >> x & 1:
                    v |= 1 << (rb * 8 - 1 - x)
            bitmaps += v.to_bytes(rb, "big")
        uni += chr(cp).encode("utf-8") + b"\xff"
    return hdr + ext + bytes(bitmaps) + bytes(uni)


def arabixel_glyphs() -> list[tuple[int, int, list[int]]]:
    src = open(ARABIXEL_C).read()
    out = []
    for m in re.finditer(r"\{ 0x([0-9A-Fa-f]+), *(\d+), \{([^}]*)\} \}", src):
        rows = [int(x, 16) for x in m.group(3).split(",")]
        if len(rows) != H:
            sys.exit(f"arabixel U+{m.group(1)}: {len(rows)} rows")
        out.append((int(m.group(1), 16), int(m.group(2)), rows))
    n = int(re.search(r"arabixel_count = (\d+);", src).group(1))
    if len(out) != n:
        sys.exit(f"arabixel: read {len(out)} glyphs, the table says {n}")
    return out


def emit_min(g: dict[int, tuple[int, list[int]]]) -> None:
    sub = {cp: v for cp, v in g.items() if any(lo <= cp <= hi for lo, hi in MIN_RANGES)}
    # gen_ark12's report is per its own RANGES; quiet it, and say ours.
    saved, sys.stderr = sys.stderr, open(os.devnull, "w")
    try:
        ark.emit(sub, MIN_DIR, "a local checkout")
    finally:
        sys.stderr.close()
        sys.stderr = saved
    for fn in ("ark12.h", "ark12.c"):
        p = os.path.join(MIN_DIR, fn)
        t = open(p).read()
        t = t.replace("./tools/gen_ark12.py", "./tools/gen_psfu.py", 2)
        t = re.sub(r" \* Hangul \(U\+3131.*?ships as LICENSE-OFL does\.\n", "", t, flags=re.S)
        t = re.sub(r" Hangul from Galmuri11\n \* [\d.]+, Copyright \(c\) 2019-2025 Lee Minseo\.",
                   "", t)
        t = t.replace("See ark12.h, LICENSE-OFL\n * and LICENSE-OFL-galmuri. This",
                      "See ark12.h and LICENSE-OFL.\n * This")
        t = t.replace("See ark12.h, LICENSE-OFL and LICENSE-OFL-galmuri.", "See ark12.h and LICENSE-OFL.")
        note = (" *\n * THE BUILT-IN SUBSET (fonts/ark12_min), for\n"
                " * CONFIG_FECKLESS_GFX_FONT_FILES: gen_psfu.py's MIN_RANGES out of\n"
                " * fonts/ark12/ark12.c, in the same format. The rest is on the SD\n"
                " * card as PSF2 files (fonts/psf), and gfx_font_load() reads them.\n *\n")
        t = t.replace(" *\n", note, 1)
        t = t.replace("Version 1.1.\n *\n *\n", "Version 1.1.\n *\n")
        open(p, "w").write(t)
    print(f"ark12_min: {len(sub)} glyphs", file=sys.stderr)


def header(files: list[tuple[str, bytes, str, str, int]]) -> str:
    rows = ""
    for name, blob, lic, desc, n in files:
        h = hashlib.sha256(blob).digest()
        hx = [", ".join(f"0x{b:02x}" for b in h[i:i + 16]) for i in (0, 16)]
        rows += (f"    {{ \"{name}\", {len(blob)}u, \"{lic}\",  /* {desc}, {n} glyphs */\n"
                 f"      {{ {hx[0]},\n        {hx[1]} }} }},\n")
    return f"""/*
 * gfx_fontfiles.h -- the font files gfx_font_load() reads, by name, with
 * each one's size and sha256, so an app can fetch and check them.
 *
 * GENERATED by tools/gen_psfu.py; do not edit. The files are
 * fonts/psf/ in this component, and each release's assets: an app
 * downloads GFX_FONT_URL_BASE "v<version>/" name, where version is this
 * component's (GFX_FONT_TAG, which its CMakeLists.txt defines from
 * idf_component.yml). Order is priority, as gfx_font_load() uses it.
 *
 * Licences: the files are OFL-1.1 (Fusion Pixel -- itself Ark Pixel,
 * Cubic 11 and Galmuri -- and the supplement drawn from Ark) and CC BY
 * 4.0 (Arabixel Basic); every licence below travels with them; the licence
 * named beside each is a file of the same release and must travel with
 * it. This header is MIT.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdint.h>

#define GFX_FONT_URL_BASE "https://github.com/Sudrien/feckless-libs-for-m5tab5/releases/download/"
#define GFX_FONT_FILES    {len(files)}

typedef struct {{
    const char *name;
    uint32_t size;
    const char *licence;    /* the file beside it that must travel with it */
    uint8_t sha256[32];
}} gfx_font_file_t;

/* static: the table is data an app compiles in, not an ABI symbol. */
static const gfx_font_file_t gfx_font_files[GFX_FONT_FILES] = {{
{rows}}};

/* The licence files a download fetches beside the fonts. */
static const char *const gfx_font_licences[] = {{
    "LICENSE-OFL", "LICENSE-OFL-fusion", "LICENSE-OFL-ark", "LICENSE-OFL-cubic11",
    "LICENSE-OFL-galmuri", "LICENSE-CC-BY",
}};
#define GFX_FONT_LICENCES 6
"""


def main() -> None:
    g = ark.reencode(ARK12_C)
    buckets: dict[str, list[tuple[int, list[int]]]] = {f[0]: [] for f in FILES}
    for cp in sorted(g):
        w, rows = g[cp]
        if is_supplement(cp):
            name = "supplement-half.psfu" if w == ark.HALF_W else "supplement-full.psfu"
            buckets[name].append((cp, rows))

    ab = arabixel_glyphs()
    os.makedirs(PSF_DIR, exist_ok=True)
    made = []
    for name, width, lic, desc in FILES:
        if name.startswith("fusion12-"):
            path = os.path.join(PSF_DIR, name)
            if not os.path.exists(path):
                sys.exit(f"{name} missing: run ./tools/gen_fusion.py first")
            blob = open(path, "rb").read()
            n = struct.unpack_from("<I", blob, 16)[0]
            made.append((name, blob, lic, desc, n))
            print(f"{name}: {n} glyphs, {len(blob)} bytes (gen_fusion.py's)", file=sys.stderr)
            continue
        if name == "arabixel.psfu":
            blob = psf2([(cp, rows) for cp, _, rows in ab], width, [w for _, w, _ in ab])
            n = len(ab)
        else:
            blob = psf2(buckets[name], width)
            n = len(buckets[name])
        open(os.path.join(PSF_DIR, name), "wb").write(blob)
        made.append((name, blob, lic, desc, n))
        print(f"{name}: {n} glyphs, {len(blob)} bytes", file=sys.stderr)

    with open(os.path.join(PSF_DIR, "SHA256SUMS"), "w") as f:
        for name, blob, *_ in made:
            f.write(f"{hashlib.sha256(blob).hexdigest()}  {name}\n")
    # The licences travel with the files: copied, so a release's assets
    # are this directory as it stands.
    for src, dst in (("ark12/LICENSE-OFL", "LICENSE-OFL"),
                     ("ark12/LICENSE-OFL-galmuri", "LICENSE-OFL-galmuri"),
                     ("arabixel/LICENSE.txt", "LICENSE-CC-BY"),
                     ("fusion/LICENSE-OFL-fusion", "LICENSE-OFL-fusion"),
                     ("fusion/LICENSE-OFL-ark", "LICENSE-OFL-ark"),
                     ("fusion/LICENSE-OFL-cubic11", "LICENSE-OFL-cubic11")):
        shutil.copyfile(os.path.join(COMP, "fonts", src), os.path.join(PSF_DIR, dst))
    with open(HEADER_OUT, "w") as f:
        f.write(header(made))
    emit_min(g)


if __name__ == "__main__":
    main()
