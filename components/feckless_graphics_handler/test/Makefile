# Host tests, moved here from the player's texttest/ with the code they
# test. texttest is the real src/gfx.c text path against shim.h's
# stand-in for ESP-IDF; the other three are header-only.
#
#   make -C test
#
# shim.c, shim.h and fake/ are copies of the player's: it keeps its own
# for its other tests.
#
# SPDX-License-Identifier: MIT

CC ?= cc

INC := -I. -Ifake -I../include -I../fonts/ark12 -I../fonts/arabixel
WARNCFLAGS := -std=c11 -O2 -Wall -Wextra -Werror -Wno-unused-parameter \
              -D_GNU_SOURCE $(INC)
CFLAGS  := -std=c11 -g -O1 -Wall -Wextra -Wno-unused-parameter \
           -fsanitize=address,undefined -fno-sanitize-recover=all \
           -fno-omit-frame-pointer $(INC)
LDFLAGS := -fsanitize=address,undefined -lm

SRCS := main.c shim.c ../src/gfx.c ../src/fontfiles.c ../fonts/ark12/ark12.c \
        ../fonts/arabixel/arabixel_tab.c ../fonts/arabixel/arabixel_shape.c

all: run run-bidi run-logcut run-bright run-blit run-font

texttest: $(SRCS) shim.h ../include/gfx.h ../include/bidiline.h \
          ../fonts/ark12/ark12.h ../fonts/arabixel/arabixel.h
	$(CC) $(CFLAGS) -o $@ $(SRCS) $(LDFLAGS)

run: texttest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./texttest

bidilinetest: bidilinetest.c ../include/bidiline.h
	$(CC) $(WARNCFLAGS) -c bidilinetest.c -o /dev/null
	$(CC) $(CFLAGS) -o $@ bidilinetest.c $(LDFLAGS)

run-bidi: bidilinetest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./bidilinetest

logcuttest: logcuttest.c ../include/logcut.h
	$(CC) $(WARNCFLAGS) -c logcuttest.c -o /dev/null
	$(CC) $(CFLAGS) -D_GNU_SOURCE -o $@ logcuttest.c $(LDFLAGS)

run-logcut: logcuttest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./logcuttest

brightnesstest: brightnesstest.c ../include/brightness.h
	$(CC) $(WARNCFLAGS) -c brightnesstest.c -o /dev/null
	$(CC) $(CFLAGS) -o $@ brightnesstest.c $(LDFLAGS)

run-bright: brightnesstest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./brightnesstest

# u-feckless-0057: gfx_blit() at every angle, with CONFIG_FECKLESS_GFX_PPA
# on: the CPU's turn (the PPA refuses its client) and the PPA's (a model
# pinned to IDF's own SRM test vector), against the documented map.
BLITSRCS := blittest.c ../src/gfx.c ../src/fontfiles.c ../fonts/ark12/ark12.c \
            ../fonts/arabixel/arabixel_tab.c ../fonts/arabixel/arabixel_shape.c

blittest: $(BLITSRCS) shim.h fake/driver/ppa.h ../include/gfx.h ../include/brightness.h
	$(CC) $(WARNCFLAGS) -DCONFIG_FECKLESS_GFX_PPA=1 -c ../src/gfx.c -o /dev/null
	$(CC) $(WARNCFLAGS) -DCONFIG_FECKLESS_GFX_PPA=1 -c blittest.c -o /dev/null
	$(CC) $(CFLAGS) -DCONFIG_FECKLESS_GFX_PPA=1 -o $@ $(BLITSRCS) $(LDFLAGS)

run-blit: blittest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./blittest cpu
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./blittest ppa

# 9026: CONFIG_FECKLESS_GFX_FONT_FILES -- gfx.c over fonts/ark12_min and
# the empty arabixel, loading fonts/psf, checked glyph for glyph against
# the full tables, which fulltab.c and the two objects below hold under
# other names.
FONTDEF := -DCONFIG_FECKLESS_GFX_FONT_FILES=1
FONTINC := -I. -Ifake -I../include -I../fonts/ark12_min -I../fonts/arabixel
FULLREN := -Dark12_runs=full_ark12_runs -Dark12_flags=full_ark12_flags \
           -Dark12_ckpt=full_ark12_ckpt -Dark12_litbase=full_ark12_litbase \
           -Dark12_lit=full_ark12_lit -Dark12_tiles=full_ark12_tiles
FONTSRCS := fonttest.c shim.c ../src/gfx.c ../src/fontfiles.c ../fonts/ark12_min/ark12.c \
            ../src/arabixel_none.c ../fonts/arabixel/arabixel_shape.c fulltab.c

full_ark12.o: ../fonts/ark12/ark12.c ../fonts/ark12/ark12.h
	$(CC) $(CFLAGS) $(FULLREN) -c -o $@ $<

full_arabixel.o: ../fonts/arabixel/arabixel_tab.c
	$(CC) $(CFLAGS) -I../fonts/arabixel -Darabixel_count=full_ab_count \
	      -Darabixel_glyphs=full_ab_glyphs -c -o $@ $<

fonttest: $(FONTSRCS) full_ark12.o full_arabixel.o fulltab.h shim.h ../include/gfx.h \
          ../include/gfx_fontfiles.h ../src/fontfiles.h ../fonts/ark12_min/ark12.h
	$(CC) $(WARNCFLAGS) $(FONTDEF) $(FONTINC) -c ../src/fontfiles.c -o /dev/null
	$(CC) $(WARNCFLAGS) $(FONTDEF) $(FONTINC) -c fonttest.c -o /dev/null
	$(CC) $(filter-out -I%,$(CFLAGS)) $(FONTDEF) $(FONTINC) -o $@ $(FONTSRCS) \
	      full_ark12.o full_arabixel.o $(LDFLAGS)

run-font: fonttest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./fonttest

clean:
	rm -f texttest bidilinetest logcuttest brightnesstest blittest fonttest \
	      full_ark12.o full_arabixel.o

.PHONY: all run run-bidi run-logcut run-bright run-blit run-font clean
