/*
 * netform_text.h -- the form's words, its own table (9035): an app tells
 * it the language with netform_set_language() and nothing else, so the
 * apps that share it need not each carry its strings in their own
 * translation files. English is the key; a language or a string not in
 * the table draws as English.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#define NETFORM_TEXT_LANGS 7

typedef struct {
    const char *s[NETFORM_TEXT_LANGS];  /* [0] English, then netform_text_langs' order */
} netform_text_row_t;

extern const char *const netform_text_langs[NETFORM_TEXT_LANGS];
extern const netform_text_row_t netform_text_rows[];
extern const int netform_text_count;

/* en in the language set, or en itself. */
const char *netform_text(const char *en);
