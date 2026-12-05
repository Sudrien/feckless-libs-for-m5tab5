#!/usr/bin/env python3
"""
gen_fusion.py -- Fusion Pixel Font 12px Monospaced as the card's CJK,
Hangul and everything-else font: fonts/psf/fusion12-half.psfu and
fusion12-full.psfu.

    ./tools/gen_fusion.py                 # fetches the pinned package
    ./tools/gen_fusion.py --src DIR       # a directory of its .woff2 files
    ./tools/gen_fusion.py --variant ja    # latin (default), zh_hans,
                                          # zh_hant, ja, ko
then ./tools/gen_psfu.py, which lists them in gfx_fontfiles.h.

WHY FUSION. Ark Pixel at 12px has about 20,000 ideographs and no Hangul
syllables; feckless filled Hangul from Galmuri11 and left the rest as
notdef, which included kanji as plain as 処 変 違. Fusion Pixel
(TakWolf, who draws Ark; https://github.com/TakWolf/fusion-pixel-font)
is Ark Pixel first, then Cubic 11 and Galmuri for what Ark lacks, on
the same 12px grid. It replaces ark12-full.psfu, ark12-half.psfu and
galmuri11-full.psfu with two files. OFL-1.1 throughout, no Reserved
Font Name; its licences (Fusion's, Ark's, Cubic 11's, Galmuri's) are
copied beside the files.

THE WHOLE FONT, NOT A SUBSET: every codepoint the variant maps, except
the Private Use Area (Ark's own icons there would shadow feckless's
U+E000) and anything wider than a full cell.

METRICS ARE PUT OFF. Each glyph goes in at its monospaced cell, 6 or 12
columns, with gfx.c's usual one column after it -- exactly how ark12's
monospaced glyphs drew. No proportional advances (Fusion has a
proportional cut; using it is later work), no baseline tuning: the 12
rows are the font's ascent (10 px) to its descent (2 px), which is the
cell Ark's 12px PNGs are drawn in.

THE SOURCE is the release's OTF in WOFF2 -- outlines, but of squares on
a 100-unit pixel grid (unitsPerEm 1200 for 12 px), so sampling each
pixel's centre with the nonzero rule gives back the drawn pixels
exactly. Pinned to the npm package that carries release 2026.08.11
split by Unicode block (the GitHub release assets are the same font in
one file each; --src takes either). Needs fontTools and brotli
(pip install fonttools brotli), unlike the other generators here: a
WOFF2 is not readable with the standard library.

SPDX-License-Identifier: MIT
"""
import argparse
import base64
import glob
import hashlib
import io
import os
import shutil
import struct
import sys
import tarfile
import urllib.request

FUSION_VERSION = "2026.08.11"
PKG_URL = ("https://registry.npmjs.org/@vp-tw/cjk-web-fonts-fusion-pixel-font/-/"
           "cjk-web-fonts-fusion-pixel-font-0.0.1.tgz")
PKG_SHA512 = "gszWH7fXiaKtxrlZJWlNR8qx5DDref3rUp/ANJPBiiKeXkA41CQBn0f8kqeucImJ2GYsWWipuu/LkEIpU4KypA=="

HERE = os.path.dirname(os.path.abspath(__file__))
COMP = os.path.join(HERE, "..")
PSF_DIR = os.path.join(COMP, "fonts", "psf")
LIC_DIR = os.path.join(COMP, "fonts", "fusion")

H = 12
UNIT = 100          # font units a pixel
ASCENT = 1000       # the top of row 0
HALF, FULL = 6, 12
PSF2_MAGIC = 0x864AB572

LICENCES = {        # in the package -> beside the files
    "LICENSE.font.txt": "LICENSE-OFL-fusion",
    "LICENSES/12px/ark-pixel/OFL.txt": "LICENSE-OFL-ark",
    "LICENSES/12px/cubic-11/OFL.txt": "LICENSE-OFL-cubic11",
    "LICENSES/12px/galmuri/LICENSE.txt": "LICENSE-OFL-galmuri",
}


def fetch() -> dict[str, bytes]:
    print(f"fetching {PKG_URL}", file=sys.stderr)
    blob = urllib.request.urlopen(PKG_URL).read()
    got = base64.b64encode(hashlib.sha512(blob).digest()).decode()
    if got != PKG_SHA512:
        sys.exit(f"gen_fusion: the package's sha512 is {got}, not the pinned one")
    out = {}
    with tarfile.open(fileobj=io.BytesIO(blob)) as t:
        for m in t.getmembers():
            if m.isfile():
                out[m.name.removeprefix("package/")] = t.extractfile(m).read()
    return out


def rasterise(font) -> dict[int, tuple[int, list[int]]]:
    """{cp: (width, rows)}, rows with bit 0 leftmost, as ark12's."""
    from fontTools.pens.recordingPen import DecomposingRecordingPen
    gs = font.getGlyphSet()
    hmtx = font["hmtx"]
    out = {}
    for cp, name in font.getBestCmap().items():
        adv = hmtx[name][0]
        if 0xE000 <= cp <= 0xF8FF or adv not in (HALF * UNIT, FULL * UNIT):
            continue
        w = adv // UNIT
        pen = DecomposingRecordingPen(gs)
        gs[name].draw(pen)
        # Edges as segments. A pixel font's outlines are straight lines;
        # a curve, should one appear, is taken by its end points.
        edges, start, cur = [], None, None
        for op, args in pen.value:
            if op == "moveTo":
                start = cur = args[0]
            elif op in ("lineTo", "curveTo", "qCurveTo"):
                p = args[-1]
                edges.append((cur, p))
                cur = p
            elif op in ("closePath", "endPath"):
                if cur and start and cur != start:
                    edges.append((cur, start))
                cur = start
        rows = []
        for r in range(H):
            y = ASCENT - (r + 0.5) * UNIT
            # Nonzero winding along the row: crossings with their direction.
            xs = []
            for (x0, y0), (x1, y1) in edges:
                if (y0 <= y < y1) or (y1 <= y < y0):
                    x = x0 + (y - y0) * (x1 - x0) / (y1 - y0)
                    xs.append((x, 1 if y1 > y0 else -1))
            xs.sort()
            bits = 0
            for c in range(w):
                x = (c + 0.5) * UNIT
                if sum(d for xc, d in xs if xc < x):
                    bits |= 1 << c
            rows.append(bits)
        out[cp] = (w, rows)
    return out


def psf2(glyphs: list[tuple[int, list[int]]], width: int) -> bytes:
    rb = (width + 7) // 8
    hdr = struct.pack("<8I", PSF2_MAGIC, 0, 32, 1, len(glyphs), H * rb, H, width)
    bits, uni = bytearray(), bytearray()
    for cp, rows in glyphs:
        for r in rows:
            v = 0
            for x in range(width):
                if r >> x & 1:
                    v |= 1 << (rb * 8 - 1 - x)
            bits += v.to_bytes(rb, "big")
        uni += chr(cp).encode("utf-8") + b"\xff"
    return hdr + bytes(bits) + bytes(uni)


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", help="a directory holding the variant's .woff2 file(s) and licences")
    ap.add_argument("--variant", default="latin", choices=["latin", "zh_hans", "zh_hant", "ja", "ko"])
    a = ap.parse_args()
    try:
        from fontTools.ttLib import TTFont
    except ImportError:
        sys.exit("gen_fusion: needs fontTools and brotli -- pip install fonttools brotli")

    sub = f"dist/12px/monospaced/{a.variant}/"
    if a.src:
        files = {os.path.relpath(p, a.src): open(p, "rb").read()
                 for p in glob.glob(os.path.join(a.src, "**", "*"), recursive=True) if os.path.isfile(p)}
        fonts = [v for k, v in files.items() if k.endswith(".woff2") and a.variant in k.lower().replace("-", "_")
                 or k.endswith(".woff2") and k.startswith(sub)]
    else:
        files = fetch()
        fonts = [v for k, v in sorted(files.items()) if k.startswith(sub) and k.endswith(".woff2")]
    if not fonts:
        sys.exit(f"gen_fusion: no 12px monospaced {a.variant} .woff2 found")

    g: dict[int, tuple[int, list[int]]] = {}
    for blob in fonts:
        f = TTFont(io.BytesIO(blob))
        if f["head"].unitsPerEm != FULL * UNIT or f["hhea"].ascent != ASCENT:
            sys.exit("gen_fusion: not the 12px design (unitsPerEm 1200, ascent 1000)")
        for cp, v in rasterise(f).items():
            g.setdefault(cp, v)

    os.makedirs(PSF_DIR, exist_ok=True)
    for width, name in ((HALF, "fusion12-half.psfu"), (FULL, "fusion12-full.psfu")):
        gl = [(cp, rows) for cp, (w, rows) in sorted(g.items()) if w == width]
        open(os.path.join(PSF_DIR, name), "wb").write(psf2(gl, width))
        print(f"{name}: {len(gl)} glyphs", file=sys.stderr)

    os.makedirs(LIC_DIR, exist_ok=True)
    for src, dst in LICENCES.items():
        hit = [v for k, v in files.items() if k.replace(os.sep, "/").endswith(src)]
        if not hit:
            sys.exit(f"gen_fusion: no {src} in the source")
        open(os.path.join(LIC_DIR, dst), "wb").write(hit[0])
    open(os.path.join(LIC_DIR, "VERSION"), "w").write(
        f"Fusion Pixel Font {FUSION_VERSION}, 12px monospaced, variant {a.variant}\n")


if __name__ == "__main__":
    main()
