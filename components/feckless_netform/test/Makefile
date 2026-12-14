# Host test for feckless_netform (9035):
#   netformtest  the form: pages, taps, typing, notes, the join's words,
#                drawn by the real gfx.c with the real feckless_keyboard.c
#                and netcheck.c, under ASan and UBSan (Defeatist's, ported)
#   texttest     the word table against netform.c's keys, seven languages
#                with matching printf conversions; netcheck's verdicts
#   warn         every source as the firmware compiles it: -O2, -Werror,
#                with test/fake standing in for FreeRTOS and esp_wifi.h
#
#   make -C components/feckless_netform/test
#
# SPDX-License-Identifier: MIT

CC ?= cc
GFX := ../../feckless_graphics_handler
KBD := ../../feckless_keyboard
NET := ../../feckless_network_handler
INC := -I../include -I../src -I$(KBD)/include -I$(NET)/include -Ifake \
       -I$(GFX)/include -I$(GFX)/fonts/ark12 -I$(GFX)/test/fake -I$(GFX)/test
CFLAGS := -std=gnu11 -g -O1 -Wall -Wextra -Werror -Wno-unused-parameter \
          -fsanitize=address,undefined -fno-sanitize-recover=all \
          -fno-omit-frame-pointer $(INC)
LDFLAGS := -fsanitize=address,undefined -lm
WARNCFLAGS := -std=gnu11 -O2 -Wall -Wextra -Werror -I$(NET)/test/fake $(INC) -include fake/warn_extra.h

GFXSRC := $(GFX)/test/shim.c $(GFX)/src/gfx.c $(GFX)/src/fontfiles.c $(GFX)/fonts/ark12/ark12.c \
          $(GFX)/fonts/arabixel/arabixel_tab.c $(GFX)/fonts/arabixel/arabixel_shape.c
FORM := ../src/netform.c ../src/netcheck.c ../src/netform_text.c
HDR := $(wildcard ../include/*.h ../src/*.h)

all: run warn

netformtest: netformtest.c $(FORM) $(HDR)
	$(CC) $(CFLAGS) -I$(GFX)/fonts/arabixel -o $@ netformtest.c $(FORM) $(KBD)/src/feckless_keyboard.c $(KBD)/src/kbd_cands.c \
	    $(GFXSRC) $(LDFLAGS)

texttest: texttest.c $(FORM) $(HDR)
	$(CC) $(CFLAGS) -o $@ texttest.c ../src/netcheck.c ../src/netform_text.c $(LDFLAGS)

run: netformtest texttest
	./netformtest
	./texttest ../src/netform.c

warn:
	for f in ../src/*.c; do $(CC) $(WARNCFLAGS) -c -o /dev/null $$f || exit 1; done

clean:
	rm -f netformtest texttest

.PHONY: all run warn clean
