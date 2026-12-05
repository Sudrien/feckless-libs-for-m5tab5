# Host test for feckless_console (9030):
#   pathtest  fcon_path(), under ASan and UBSan
#   rx_host   src/ymodem.c on stdin/stdout, with a stdio stand-in for the
#             card writer (fakewriter.c)
#   run       ./run.sh: rx_host against lrzsz's sz -- YMODEM and
#             YMODEM-G, a batch, an empty file and one over 1 MB, -f, and
#             a transfer cut partway. Needs sz (apt install lrzsz).
#
#   make -C components/feckless_console/test
#
# SPDX-License-Identifier: MIT

CC ?= cc
INC := -I../include -I../src -Ifake -I../../feckless_storage_handler/include
CFLAGS := -std=gnu11 -g -O1 -Wall -Wextra -Werror \
          -fsanitize=address,undefined -fno-sanitize-recover=all \
          -fno-omit-frame-pointer $(INC)
LDFLAGS := -fsanitize=address,undefined

all: path run

pathtest: pathtest.c ../src/paths.c fakewriter.c ../include/feckless_console.h
	$(CC) $(CFLAGS) -o $@ pathtest.c ../src/paths.c fakewriter.c $(LDFLAGS)

path: pathtest
	./pathtest

# -O2 without the sanitizers: run.sh pushes megabytes through it.
rx_host: rx_host.c ../src/ymodem.c fakewriter.c ../include/feckless_ymodem.h
	$(CC) -std=gnu11 -O2 -Wall -Wextra -Werror $(INC) -o $@ rx_host.c ../src/ymodem.c fakewriter.c

run: rx_host
	./run.sh

clean:
	rm -f pathtest rx_host

.PHONY: all path run clean
