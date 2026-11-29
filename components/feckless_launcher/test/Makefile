# Host test for feckless_launcher_decide(), compiled from the header.
#
#   make -C components/feckless_launcher/test
#
# SPDX-License-Identifier: MIT

CC ?= cc
CFLAGS := -std=c11 -g -O1 -Wall -Wextra -Werror -Wno-unused-parameter \
          -fsanitize=address,undefined -fno-sanitize-recover=all \
          -fno-omit-frame-pointer -I../include
LDFLAGS := -fsanitize=address,undefined

all: run

launchertest: launchertest.c ../include/feckless_launcher.h
	$(CC) $(CFLAGS) -o $@ launchertest.c $(LDFLAGS)

run: launchertest
	./launchertest

clean:
	rm -f launchertest
.PHONY: all run clean
