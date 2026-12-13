/*
 * wifiadd.h -- the scan and the join behind netform, on a task. 9035.
 *
 * Defeatist's wifiadd.c (its u-defeatist-0048). Both block for seconds
 * -- a scan about four, a join up to two of wifi_join()'s timeouts -- and
 * a form is driven from the app's UI task, which must not wait. So each
 * is a short task of its own, and the result is a copy fetched by
 * generation: netform_poll() asks wifiadd_take() and hands anything new
 * to the form. One job at a time, for the whole app.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "netcheck.h"
#include "wifi.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WIFIADD_SEEN_MAX (64)

typedef enum { WIFIADD_NONE = 0, WIFIADD_SCAN, WIFIADD_JOIN } wifiadd_job_t;

/* A job finished: what it was and what came of it. About 2.8 KB: keep
 * one static, not on a task's stack. */
typedef struct {
    wifiadd_job_t job;
    int n;                  /* SCAN: networks in seen, or -1 */
    wifi_seen_t seen[WIFIADD_SEEN_MAX];
    esp_err_t err;          /* JOIN: wifijoin_try()'s answer */
} wifiadd_result_t;

/* Start one. false while another runs, or if the task would not start
 * (then the result is n -1 or ESP_ERR_NO_MEM, delivered as any other).
 * The password is copied, and cleared once tried. */
bool wifiadd_scan(void);
bool wifiadd_join(const char *ssid, const char *pass, netcheck_net_t net);
bool wifiadd_busy(void);

/* The latest finished job if it is newer than *gen: copied into out,
 * *gen moved on, true. */
bool wifiadd_take(uint32_t *gen, wifiadd_result_t *out);

#ifdef __cplusplus
}
#endif
