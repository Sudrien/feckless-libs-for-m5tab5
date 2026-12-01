# Host tests: micpcm.h, moved here from the player's texttest/ with the
# header; and 9019's hidrpt.c and kbdq.h, moved from Jinxed Writer's
# test/ with the keyboard driver.
#
#   make -C test
#
# SPDX-License-Identifier: MIT

CC ?= cc

WARNCFLAGS := -std=c11 -O2 -Wall -Wextra -Werror -Wno-unused-parameter \
              -D_GNU_SOURCE -I. -I../include -I../private_include
CFLAGS  := -std=c11 -g -O1 -Wall -Wextra -Wno-unused-parameter \
           -fsanitize=address,undefined -fno-sanitize-recover=all \
           -fno-omit-frame-pointer -I. -I../include -I../private_include
LDFLAGS := -fsanitize=address,undefined -lm

all: run-micpcm run-hidrpt run-kbdq

micpcmtest: micpcmtest.c ../include/micpcm.h
	$(CC) $(WARNCFLAGS) -c micpcmtest.c -o /dev/null
	$(CC) $(CFLAGS) -D_GNU_SOURCE -o $@ micpcmtest.c $(LDFLAGS)

run-micpcm: micpcmtest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./micpcmtest

hidrpttest: hidrpttest.c ../src/hidrpt.c ../private_include/hidrpt.h
	$(CC) $(WARNCFLAGS) -c hidrpttest.c -o /dev/null
	$(CC) $(CFLAGS) -o $@ hidrpttest.c ../src/hidrpt.c $(LDFLAGS)

run-hidrpt: hidrpttest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./hidrpttest

kbdqtest: kbdqtest.c ../private_include/kbdq.h
	$(CC) $(WARNCFLAGS) -c kbdqtest.c -o /dev/null
	$(CC) $(CFLAGS) -o $@ kbdqtest.c $(LDFLAGS)

# kbdqtest old: the policy before Jinxed's u-jinxed-0020, which loses releases
run-kbdq: kbdqtest
	ASAN_OPTIONS=detect_leaks=1:abort_on_error=0 ./kbdqtest && ./kbdqtest old

clean:
	rm -f micpcmtest hidrpttest kbdqtest

.PHONY: all run-micpcm run-hidrpt run-kbdq clean
