/*
 * mailsend_box.h -- mailsend() from a boxed app (9021).
 *
 * mailsend.c speaks SMTP over lwIP's sockets and Mbed TLS, which a box
 * does not hand an app. So in an ELF built for a box (feckless_abi_box_elf())
 * feckless_mail compiles src/mailsend_box.c in place of mailsend.c and
 * mailsmtp.c: mailsend() and mailsend_with() put their arguments in one
 * request and import feckless_box_mailsend(), which the launcher answers
 * with its own mailsend_with() (feckless_box_calls' box_mail.c). The
 * account, the message and every attachment are copied into the launcher
 * before it starts, the result copied back when it is done.
 *
 * The request is laid out by the app and read by the launcher, which are
 * built by one compiler for one target: its layout is the ABI.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdint.h>

#include "mailcfg.h"
#include "mailsend.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const mailcfg_t         *cfg;
    const char              *subject;
    const char              *body;
    const mailsend_attach_t *att;           /* n_att of them, or NULL */
    uint32_t                 n_att;
    uint32_t                 timeout_ms;
    int64_t                  date;
    mailsend_result_t       *res;           /* or NULL */
} mailsend_box_req_t;

/* The box section's import (feckless_abi's sections/box.txt). */
mailsend_err_t feckless_box_mailsend(const mailsend_box_req_t *req);

#ifdef __cplusplus
}
#endif
