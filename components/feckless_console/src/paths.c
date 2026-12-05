/*
 * paths.c -- fcon_path(), Avoidant's vol_path(), by itself so the host
 * test checks it (9030).
 *
 * SPDX-License-Identifier: MIT
 */
#include "feckless_console.h"

#include <stdio.h>
#include <string.h>

bool fcon_path(const char *in, char *out, size_t out_len)
{
    while (*in == '/') in++;
    for (const char *p = in; (p = strstr(p, "..")) != NULL; p += 2) {
        bool start = p == in || p[-1] == '/';
        bool end = p[2] == '\0' || p[2] == '/';
        if (start && end) return false;
    }
    int n = snprintf(out, out_len, "/%s", in);
    if (n < 0 || (size_t)n >= out_len) return false;
    size_t l = strlen(out);
    while (l > 1 && out[l - 1] == '/') out[--l] = '\0';
    return storage_of_path(out) != STORAGE_COUNT;
}
