# Feckless Graphics Handler for Tab5

The M5Stack Tab5's display, as an ESP-IDF component: the panel and its
backlight, and `gfx`, the framebuffer and drawing layer on top. Pulled
out of
[Defeatist Music Player for M5Tab5](https://github.com/Sudrien/defeatist-music-player-for-m5tab5),
where it was written and where it runs; the long comments in the source
are that project's record of why each thing is the way it is, and they
came along unchanged.

| Header | What it is |
|---|---|
| `lcd.h` | The panel over MIPI-DSI (720 x 1280, RGB565) -- ST7121, ST7123 or ILI9881C, found at start -- and the PWM backlight |
| `gfx.h` | One framebuffer in PSRAM, blitted to the panel by DMA2D; rotation in quarter turns; rectangles, circles, polygons, digits; text in Ark Pixel 12px with CJK, Arabic shaping and right-to-left lines; a brightness filter applied at blit time |
| `brightness.h` | A brightness setting mapped onto backlight duty plus that filter, so the low end does not fall off a cliff. Header-only |
| `bidiline.h` | Right-to-left line order, brackets and mirroring. Header-only |
| `logcut.h` | Shortening a UTF-8 string for a log line without splitting a letter. Header-only |
| `ark12.h`, `arabixel.h` | The two font tables gfx draws from |
| `gfx_fontfiles.h` | The font files `gfx_font_load()` reads off the card, with sizes and sha256s (9026) |

Styled text -- `gfx_draw_text_style()`, bold, heavy and italic from the
same glyphs, for Jinxed Writer's markdown -- looks like this at scales 2
to 4 (9006-9008):

![Bold, italic, bold italic and heavy at scales 2, 3 and 4](bold.png)

All three Tab5 panels: the ST7121, the ST7123 (boards from October
2025) and the first boards' ILI9881C, told apart at start by the touch
controller beside each, as esp-bsp's m5stack_tab5 and M5GFX do. The
ST7121 runs this component's own settings; the other two take esp-bsp's
timing and init tables (`src/ili9881c_init.h`, `src/st7123_init.h`,
Apache-2.0, from its `priv_include/`). Only the ST7121 has been run
here.

## Using it

```yaml
# main/idf_component.yml
dependencies:
  feckless_graphics_handler:
    git: https://github.com/Sudrien/feckless-libs-for-m5tab5.git
    path: components/feckless_graphics_handler
    version: "v0.1.0"
```

and `feckless_graphics_handler` in `main`'s `REQUIRES`.

```c
/* LCD_RST (P4 of the expander at 0x43) released, ~100 ms ago. */
esp_lcd_panel_handle_t panel;
lcd_init(&panel);
gfx_init(panel, LCD_H_RES, LCD_V_RES);
gfx_fill_rect(0, 0, gfx_w(), gfx_h(), 0x0000);
gfx_draw_text(16, 16, "hello", 2, gfx_w() - 32, 0xFFFF);
gfx_blit(0, gfx_h());
lcd_backlight_set(80);
```

## What the application must do

**Release the panel from reset.** LCD_RST is on the PI4IOE5V6416 at
0x43, not a GPIO, and this component does not drive the expanders. See
`lcd.h`.

**Optionally, vendor the instrumented esp_lcd.** The player replaces the
DSI underrun ISR's log call with a counter (its
`cmake/dpi_instrument.cmake`). That has to run before `project.cmake`,
so it is the application's; without it underruns log as stock IDF does.

**At 90, 180 and 270 degrees, the PPA turns each blit** (u-feckless-0057,
`CONFIG_FECKLESS_GFX_PPA`, on by default): the P4's scale-rotate-mirror
engine, through IDF's `esp_driver_ppa`, which this component now
requires. Nothing to call; a band the brightness filter is dimming, or
any band after the PPA has refused one, is turned on the CPU as before.
The engine reads PSRAM over DMA2D, so a project with PSRAM ECC or flash
encryption on gets the driver's refusal and the CPU path.

**Fonts from the card** (`CONFIG_FECKLESS_GFX_FONT_FILES`, 9026, off by
default). On, the firmware carries only `fonts/ark12_min` -- Latin through
Extended-A, common punctuation, the fractions, U+E000; a few KB rather
than about 385 KB -- and the rest is drawn from the PSF2 files in
`fonts/psf` once the app has put them somewhere and called
`gfx_font_load(dir)`. Until then anything else is a notdef box, and
`gfx_font_wanted()` returns the first such codepoint, for an app to offer
the download on. Each release has the files as assets, at
`GFX_FONT_URL_BASE GFX_FONT_TAG "/" name`; `gfx_fontfiles.h` has each
one's size and sha256. It changes what the ABI's `ark12_*` and
`arabixel_*` tables hold, so it is the launcher's choice, and an app that
reads those tables itself must be built with the same setting.

**Ship the font licences.** Ark Pixel is OFL-1.1: `fonts/ark12/LICENSE-OFL`
goes with any redistribution of firmware built with it. So does
`fonts/ark12/LICENSE-OFL-galmuri`: the table's Hangul is Galmuri11 by
Lee Minseo (https://github.com/quiple/galmuri), OFL-1.1 too. Arabixel Basic's
table is CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/; `fonts/arabixel/LICENSE.txt`) and
keeps its credit and change note. The card's files are Fusion Pixel
(9032): its licence and Ark Pixel's, Cubic 11's and Galmuri's are in
`fonts/fusion/` and `fonts/psf/`, and travel with the files. Everything else here, the Arabic
shaping code in `fonts/arabixel` included, is MIT.

## The fonts

Both tables are generated and committed. `tools/gen_ark12.py` cuts Ark
Pixel's glyph PNGs at a pinned commit (`ARK_COMMIT`), with Galmuri11's
Hangul from its pinned release (`GALMURI_VERSION`, by sha256), into
`fonts/ark12/`; `tools/gen_arabixel.py` turns `Arabixel_Basic.ttf` into
`fonts/arabixel/arabixel_tab.c`. Each script says why it exists.

`tools/gen_fusion.py` (9032) rasterises Fusion Pixel Font 12px Monospaced,
a pinned release, whole, into `fonts/psf/fusion12-half.psfu` and
`fusion12-full.psfu`: Ark Pixel with Cubic 11 and Galmuri filling what
Ark lacks, 36,253 glyphs. These replace the card's ark12 and Galmuri
files. Each glyph keeps its monospaced cell; Fusion's proportional
metrics are not used yet. Needs fontTools and brotli.

`tools/gen_psfu.py` turns those two tables, and the two Fusion files, into PSF2 files for the SD card
(`fonts/psf/`, whose README lists them), the small built-in table
`fonts/ark12_min/` and `include/gfx_fontfiles.h` (9025).

## Tests

```
make -C test
```

`texttest` is the real `src/gfx.c` text path on the host, against
`shim.h`'s stand-in for ESP-IDF; the other three are header-only.
`fonttest` builds it with `CONFIG_FECKLESS_GFX_FONT_FILES` and checks
every glyph `fonts/psf` gives back against the full built-in tables
(Fusion's own Hangul Compatibility Jamo excepted).

## Licence

MIT (`LICENSE`), except the font data as above: `fonts/ark12` is
OFL-1.1 (Ark Pixel, and Galmuri for the Hangul), and `fonts/arabixel/Arabixel_Basic.ttf` and `arabixel_tab.c` are
CC BY 4.0.
