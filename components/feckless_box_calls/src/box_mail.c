/* SPDX-License-Identifier: MIT
 *
 * mailsend() for a boxed app (9021): feckless_box_mailsend(), the box
 * section's, answered with the launcher's own mailsend_with()
 * (feckless_mail's mailsend_box.h says how the app's side asks).
 *
 * - Everything the request names is checked against the box and copied
 *   into the launcher first -- the account, the subject, the body, each
 *   attachment's name, type and bytes -- into one block of the launcher's
 *   heap, so nothing of the app's is read once the send has started.
 * - The send runs on a task of its own with an internal stack: mailsend()
 *   wants MAILSEND_MIN_STACK, and a host task's stack is 8 KB and can be
 *   PSRAM (u-feckless-0082), which TLS with the AES engine's DMA should not
 *   be on. The app's thread waits for it in slices; an app being stopped
 *   stops waiting, and the send goes on to its end and frees itself.
 * - Unlocked: a send takes seconds, up to the timeout the app gave.
 *
 * Built where mailsend.h is (the launcher links feckless_mail) and the
 * network is; otherwise the table is empty and an app that imports it is
 * refused by name.
 */
#include <string.h>

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#include "feckless_umode_load.h"
#include "box_calls_priv.h"

#if __has_include("mailsend_box.h") && !defined(FECKLESS_BOX_NO_NET)

#include "esp_heap_caps.h"
#include "esp_log.h"
#include "mailsend_box.h"

static const char *TAG = "box_mail";

#define SLICE_MS        100                 /* box_rtos.c's */
#define SEND_STACK      (MAILSEND_MIN_STACK + 4096)
#define ATT_MAX         8                   /* attachments in one mail */
#define SUBJECT_MAX     1024
#define TEXT_MAX        (8u << 20)          /* a body, or a type or name, at most */

typedef struct {
    mailcfg_t          cfg;
    const char        *subject, *body;
    mailsend_attach_t  att[ATT_MAX];
    uint32_t           n_att, timeout_ms;
    int64_t            date;
    mailsend_result_t  res;
    mailsend_err_t     err;
    SemaphoreHandle_t  done;
    bool               finished;            /* the send is over (under s_mux) */
    bool               orphan;              /* the app stopped waiting: the task frees it */
    uint8_t           *block;               /* the copies */
    size_t             block_len;
} job_t;

static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;

static void job_free(job_t *j)
{
    if (!j) return;
    if (j->done) vSemaphoreDelete(j->done);
    if (j->block) {
        memset(j->block, 0, j->block_len);
        heap_caps_free(j->block);
    }
    memset(&j->cfg, 0, sizeof j->cfg);      /* the password */
    heap_caps_free(j);
}

static void send_task(void *arg)
{
    job_t *j = arg;
    j->err = mailsend_with(&j->cfg, j->subject, j->body, j->n_att ? j->att : NULL, j->n_att,
                           j->date, j->timeout_ms, &j->res);
    portENTER_CRITICAL(&s_mux);
    j->finished = true;
    const bool orphan = j->orphan;
    portEXIT_CRITICAL(&s_mux);
    if (!orphan) {
        xSemaphoreGive(j->done);            /* the waiter frees it, after this */
    } else {
        ESP_LOGW(TAG, "the app stopped during a send; it ended %d", (int)j->err);
        job_free(j);
    }
    vTaskDelete(NULL);
}

/* An app string's length, or -1: within max and the box. */
static int32_t slen(win_t *w, uint32_t p, uint32_t max)
{
    return p ? feckless_umode_strlen(w, (uintptr_t)p, max) : -1;
}

/* (const mailsend_box_req_t *) -> mailsend_err_t */
H(c_feckless_box_mailsend)
{
    *ret = (uint32_t)MAILSEND_ERR_CONFIG;
    mailsend_box_req_t r;
    if (!ok_ptr(w, a[0], sizeof r)) return true;
    memcpy(&r, (const void *)(uintptr_t)a[0], sizeof r);
    const uint32_t cfg = (uint32_t)(uintptr_t)r.cfg, att = (uint32_t)(uintptr_t)r.att,
                   res = (uint32_t)(uintptr_t)r.res;
    if (res && !ok_ptr(w, res, sizeof(mailsend_result_t))) return true;
    mailsend_result_t *out = res ? (mailsend_result_t *)(uintptr_t)res : NULL;
    if (out) memset(out, 0, sizeof *out);

    /* What is copied, and how much room it takes. */
    const int32_t ls = slen(w, (uint32_t)(uintptr_t)r.subject, SUBJECT_MAX);
    const int32_t lb = slen(w, (uint32_t)(uintptr_t)r.body, TEXT_MAX);
    bool bad = !ok_ptr(w, cfg, sizeof(mailcfg_t)) || ls < 0 || lb < 0 || r.n_att > ATT_MAX ||
               (r.n_att && !ok_ptr(w, att, r.n_att * sizeof(mailsend_attach_t)));
    mailsend_attach_t in[ATT_MAX];
    int32_t ln[ATT_MAX] = { 0 }, lt[ATT_MAX] = { 0 };
    size_t need = (size_t)ls + 1 + (size_t)lb + 1;
    for (uint32_t i = 0; !bad && i < r.n_att; i++) {
        memcpy(&in[i], (const void *)(uintptr_t)(att + i * sizeof(mailsend_attach_t)), sizeof in[i]);
        ln[i] = slen(w, (uint32_t)(uintptr_t)in[i].name, MAILSEND_NAME_MAX + 1);
        lt[i] = in[i].type ? slen(w, (uint32_t)(uintptr_t)in[i].type, 128) : 0;
        bad = ln[i] < 0 || lt[i] < 0 || in[i].len > TEXT_MAX ||
              (in[i].len && !ok_ptr(w, (uint32_t)(uintptr_t)in[i].data, (uint32_t)in[i].len));
        need += (size_t)ln[i] + 1 + (size_t)lt[i] + 1 + in[i].len;
    }
    if (bad) {
        if (out) {
            out->err = MAILSEND_ERR_CONFIG;
            strcpy(out->why, "The message could not be read");
        }
        return true;
    }

    job_t *j = heap_caps_calloc(1, sizeof *j, MALLOC_CAP_8BIT);
    uint8_t *b = heap_caps_malloc(need, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!b) b = heap_caps_malloc(need, MALLOC_CAP_8BIT);
    SemaphoreHandle_t done = xSemaphoreCreateBinary();
    if (!j || !b || !done) {
        if (done) vSemaphoreDelete(done);
        heap_caps_free(b);
        heap_caps_free(j);
        *ret = (uint32_t)MAILSEND_ERR_NOMEM;
        if (out) { out->err = MAILSEND_ERR_NOMEM; strcpy(out->why, "Out of memory"); }
        return true;
    }
    j->block = b;
    j->block_len = need;
    j->done = done;
    memcpy(&j->cfg, (const void *)(uintptr_t)cfg, sizeof j->cfg);
    uint8_t *p = b;
    memcpy(p, r.subject, (size_t)ls + 1); j->subject = (const char *)p; p += ls + 1;
    memcpy(p, r.body, (size_t)lb + 1);    j->body = (const char *)p;    p += lb + 1;
    for (uint32_t i = 0; i < r.n_att; i++) {
        memcpy(p, in[i].name, (size_t)ln[i] + 1); j->att[i].name = (const char *)p; p += ln[i] + 1;
        if (in[i].type) {
            memcpy(p, in[i].type, (size_t)lt[i] + 1); j->att[i].type = (const char *)p;
        }
        p += lt[i] + 1;
        if (in[i].len) memcpy(p, in[i].data, in[i].len);
        j->att[i].data = p;
        j->att[i].len = in[i].len;
        p += in[i].len;
    }
    j->n_att = r.n_att;
    j->timeout_ms = r.timeout_ms;
    j->date = r.date;

    if (xTaskCreatePinnedToCore(send_task, "box_mail", SEND_STACK, j, 5, NULL, tskNO_AFFINITY) != pdPASS) {
        job_free(j);
        *ret = (uint32_t)MAILSEND_ERR_NOMEM;
        if (out) { out->err = MAILSEND_ERR_NOMEM; strcpy(out->why, "Out of memory"); }
        return true;
    }
    for (;;) {
        if (xSemaphoreTake(done, pdMS_TO_TICKS(SLICE_MS)) == pdTRUE) break;
        if (feckless_umode_app_stopping(feckless_umode_app_loaded())) {
            portENTER_CRITICAL(&s_mux);
            const bool finished = j->finished;
            if (!finished) j->orphan = true;
            portEXIT_CRITICAL(&s_mux);
            if (!finished) return true;     /* the task frees it */
            /* Over, and its give on the way: wait for it, so the
             * semaphore is not deleted under the task. */
            (void)xSemaphoreTake(done, portMAX_DELAY);
            break;
        }
    }
    *ret = (uint32_t)j->err;
    if (out) *out = j->res;
    job_free(j);
    return true;
}

const feckless_umode_call_t box_mail_calls[] = {
    FNU(feckless_box_mailsend),
};
const uint32_t box_mail_calls_n = sizeof box_mail_calls / sizeof box_mail_calls[0];

#else

const feckless_umode_call_t box_mail_calls[1];
const uint32_t box_mail_calls_n = 0;

#endif
