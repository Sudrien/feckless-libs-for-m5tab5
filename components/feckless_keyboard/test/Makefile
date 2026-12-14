# Host test for feckless_keyboard:
#   kbdtest   the stagger, every pixel's tap against the key drawn over
#             it, shift, the symbol page, and every printable character
#             having a key (8011; 8010's checked the lift against Spurious)
#   candtest  9039: the candidate strip, and the tables' binary search over
#             the real ime/ files
#   preview   render.c: the four states drawn by the real gfx.c, as PPMs;
#             not part of `all`, for looking at
#
#   make -C components/feckless_keyboard/test
#
# gfx.h is the real one; feckless_graphics_handler's test/fake has the two
# ESP-IDF headers it includes. The gfx calls are recorded by kbdtest.c.
#
# SPDX-License-Identifier: MIT

CC ?= cc
GFX := ../../feckless_graphics_handler
INC := -I../include -I$(GFX)/include -I$(GFX)/fonts/ark12 -I$(GFX)/test/fake -I$(GFX)/test
CFLAGS := -std=c11 -g -O1 -Wall -Wextra -Werror \
          -fsanitize=address,undefined -fno-sanitize-recover=all \
          -fno-omit-frame-pointer $(INC)
LDFLAGS := -fsanitize=address,undefined
WARNCFLAGS := -std=c11 -O2 -Wall -Wextra -Werror $(INC)

all: run warn

SRC := ../src/feckless_keyboard.c ../src/kbd_cands.c

kbdtest: kbdtest.c $(SRC) ../include/feckless_keyboard.h
	$(CC) $(CFLAGS) -o $@ kbdtest.c $(SRC) $(LDFLAGS)

# 9039: the strip and the tables' search, over the real ime/ files
candtest: candtest.c $(SRC) ../include/feckless_keyboard.h
	$(CC) $(CFLAGS) -o $@ candtest.c $(SRC) $(LDFLAGS)

run: kbdtest candtest
	./kbdtest
	./candtest ../ime/ime-ja.txt ../ime/ime-zh.txt

# The component as the firmware compiles it: -O2, every warning an error.
warn:
	for f in $(SRC); do $(CC) $(WARNCFLAGS) -c -o /dev/null $$f || exit 1; done

GFXSRC := $(GFX)/test/shim.c $(GFX)/src/gfx.c $(GFX)/src/fontfiles.c $(GFX)/fonts/ark12/ark12.c \
          $(GFX)/fonts/arabixel/arabixel_tab.c $(GFX)/fonts/arabixel/arabixel_shape.c

preview: render.c ../src/feckless_keyboard.c ../include/feckless_keyboard.h
	$(CC) -std=c11 -O1 -D_GNU_SOURCE -Wno-unused-parameter $(INC) -I$(GFX)/fonts/arabixel \
	    -o render render.c $(SRC) $(GFXSRC) -lm
	./render

clean:
	rm -f kbdtest candtest render kb_*.ppm

.PHONY: all run warn preview clean
