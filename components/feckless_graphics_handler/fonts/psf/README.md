# fonts/psf

The fonts as PSF2 files (the Linux console font format), for
`CONFIG_FECKLESS_GFX_FONT_FILES`: an app puts them on the SD card, and
`gfx_font_load()` reads them. Each release carries them as assets too, so
an app can fetch the ones its build expects -- `gfx_fontfiles.h` lists
them with their sizes and sha256s.

| File | What | Cell | Glyphs | Licence |
|---|---|---|---|---|
| `fusion12-half.psfu` | Fusion Pixel 12px Monospaced | 6x12 | 1,078 | OFL-1.1, `LICENSE-OFL-fusion` |
| `fusion12-full.psfu` | Fusion Pixel 12px Monospaced | 12x12 | 35,175 | OFL-1.1, `LICENSE-OFL-fusion` |
| `supplement-half.psfu` | drawn here: `tools/ipa12.py`'s IPA | 6x12 | 88 | OFL-1.1, `LICENSE-OFL` |
| `supplement-full.psfu` | drawn here: U+E000, three halves | 12x12 | 1 | OFL-1.1, `LICENSE-OFL` |
| `arabixel.psfu` | Arabixel Basic | 12x12 | 226 | CC BY 4.0, `LICENSE-CC-BY` |

One file a source font and a cell width: PSF2 has one cell size a file,
and keeping each source apart keeps each file under exactly one licence.
The supplement is this project's drawing but made from Ark's glyphs and
strokes (turned, mirrored, copied), so it is a Modified Version of Ark,
and OFL like it.

Fusion Pixel is Ark Pixel first, then Cubic 11 and Galmuri; their
licences (`LICENSE-OFL-ark`, `LICENSE-OFL-cubic11`, `LICENSE-OFL-galmuri`)
travel with it.

**Generated, not edited.** `tools/gen_fusion.py` writes the two Fusion
files from the pinned release. `tools/gen_psfu.py` writes the rest from
the committed tables (`fonts/ark12/ark12.c`, `fonts/arabixel/arabixel_tab.c`),
and `../ark12_min/` and `../../include/gfx_fontfiles.h` with it. Run it
after `gen_ark12.py` or `gen_arabixel.py`. `SHA256SUMS` is for
`sha256sum -c`.

**Reading them elsewhere.** They are ordinary PSF2 with a Unicode table:
`file` names them, psftools' `psf2txt` prints them. `arabixel.psfu` has
one addition in the room the format leaves: its `headersize` is 32 plus a
block, before the glyphs, of `"FKAD"`, a little-endian u32 count, and one
byte a glyph, its advance -- Arabic joins, so a glyph moves the pen by
its own width with no column after it. A reader that does not know the
block skips it, because `headersize` says where the glyphs start.

The licences beside the files are copies, so the directory as it stands
is what travels: a font file goes nowhere without its licence.
