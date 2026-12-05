/*
 * sha256.h -- SHA-256, for checking a file on the card against the
 * sender's. Avoidant's sha256.c (FIPS 180-4, written for it), moved here
 * with the console (9030); the names carry fcon_ so a firmware that has
 * its own SHA-256 links both. Private to the component.
 *
 * Vendored rather than taken from Mbed TLS: Mbed TLS 4.0 (ESP-IDF 6.1)
 * dropped the legacy mbedtls/sha256.h, and reaching SHA-256 through PSA
 * differs again from the 3.x path on IDF 5.x -- the same reason
 * defeatist-music-player-for-m5tab5 vendors its AES. One small
 * implementation builds on every IDF.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t h[8];
    uint64_t len;       /* bytes so far */
    uint8_t  buf[64];
    size_t   used;
} fcon_sha256_t;

void fcon_sha256_init(fcon_sha256_t *s);
void fcon_sha256_update(fcon_sha256_t *s, const void *data, size_t n);
void fcon_sha256_final(fcon_sha256_t *s, uint8_t out[32]);
