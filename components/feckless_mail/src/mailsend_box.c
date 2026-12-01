/*
 * mailsend_box.c -- mailsend() and mailsend_with() in an ELF built for a
 * box (9021, mailsend_box.h): the arguments as one request, sent by the
 * launcher.
 *
 * SPDX-License-Identifier: MIT
 */
#include "mailsend.h"
#include "mailsend_box.h"

mailsend_err_t mailsend_with(const mailcfg_t *cfg, const char *subject, const char *body,
                             const mailsend_attach_t *att, size_t n_att,
                             int64_t date, uint32_t timeout_ms, mailsend_result_t *res)
{
    const mailsend_box_req_t req = {
        .cfg = cfg, .subject = subject, .body = body,
        .att = att, .n_att = (uint32_t)n_att,
        .timeout_ms = timeout_ms, .date = date, .res = res,
    };
    return feckless_box_mailsend(&req);
}

mailsend_err_t mailsend(const mailcfg_t *cfg, const char *subject, const char *body,
                        int64_t date, uint32_t timeout_ms, mailsend_result_t *res)
{
    return mailsend_with(cfg, subject, body, NULL, 0, date, timeout_ms, res);
}
