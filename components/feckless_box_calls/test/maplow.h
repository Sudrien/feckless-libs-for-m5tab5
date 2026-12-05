/*
 * maplow.h -- memory below 4 GB for a box, on any host.
 *
 * A box's addresses are 32 bits, as on the P4, so the tests map its
 * memory low. MAP_32BIT says so on x86-64 only; elsewhere (aarch64, a
 * Raspberry Pi) this asks for a few low addresses as hints, refusing to
 * replace anything there, and takes the first mapping that lands below
 * 4 GB. MAP_FAILED if none does.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>

static inline void *map_low(size_t n)
{
#ifdef MAP_32BIT
    return mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
#else
#ifdef MAP_FIXED_NOREPLACE
    const int fixed = MAP_FIXED_NOREPLACE;
#else
    const int fixed = 0;
#endif
    for (uintptr_t hint = 0x10000000u; hint < 0xf0000000u; hint += 0x01000000u) {
        void *p = mmap((void *)hint, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | fixed, -1, 0);
        if (p == MAP_FAILED) continue;
        if ((uintptr_t)p <= 0xffffffffu - n) return p;
        munmap(p, n);
    }
    return MAP_FAILED;
#endif
}
