/*
 * netform_run.c -- the form's glue over wifiadd.h
 * (9035): what Defeatist's panel.c did around netform, so each app does
 * not copy it.
 *
 * SPDX-License-Identifier: MIT
 */
#include <string.h>

#include "esp_log.h"
#include "netform.h"
#include "wifiadd.h"

static const char *TAG = "feckless_netform";

static uint32_t s_gen;
static wifiadd_result_t s_res;              /* 2.8 KB: not the UI task's stack */

void netform_open(netform_t *f, int x, int y, int w, int h, const uint16_t c[10])
{
    (void)wifiadd_take(&s_gen, &s_res);     /* an older job's result is not this one's */
    memset(f, 0, sizeof *f);
    netform_fit(f, x, y, w, h);
    if (c) {
        f->bg = c[0]; f->row = c[1]; f->field = c[2]; f->key = c[3]; f->text = c[4];
        f->dim = c[5]; f->edge = c[6]; f->go = c[7]; f->bad = c[8]; f->on = c[9];
    } else {
        /* RGB565: dark grey, white text, green go, red bad */
        f->bg = 0x0000; f->row = 0x2104; f->field = 0x18C3; f->key = 0x39E7; f->text = 0xFFFF;
        f->dim = 0x8410; f->edge = 0x4208; f->go = 0x07E0; f->bad = 0xF800; f->on = 0x07E0;
    }
    netform_begin(f);
    if (!wifiadd_scan()) netform_set_scan(f, NULL, -1);    /* a scan still running */
    ESP_LOGI(TAG, "add a network: scanning");
}

bool netform_poll(netform_t *f)
{
    if (!wifiadd_take(&s_gen, &s_res)) return false;
    if (s_res.job == WIFIADD_SCAN) {
        netform_set_scan(f, s_res.seen, s_res.n);
    } else if (s_res.job == WIFIADD_JOIN) {
        netform_set_status(f, s_res.err == ESP_OK ? NETFORM_JOINED : NETFORM_FAILED, s_res.err);
        if (s_res.err == ESP_OK) netform_forget_pass(f);
    }
    return true;
}

netform_result_t netform_touch(netform_t *f, int tx, int ty)
{
    const netform_result_t r = netform_tap(f, tx, ty);
    switch (r) {
    case NETFORM_CLOSE:
        ESP_LOGI(TAG, "add a network: %s", f->status == NETFORM_JOINED ? "done" : "cancelled");
        netform_done(f);
        break;
    case NETFORM_SCAN:
        if (!wifiadd_scan()) netform_set_scan(f, NULL, -1);
        break;
    case NETFORM_JOIN: {
        /* The password stays in the form until the join works or the form
         * closes, so a typo is fixed rather than retyped. */
        const netcheck_net_t net = f->from_scan ? netcheck_net(f->auth) : NETCHECK_NET_UNKNOWN;
        if (wifiadd_join(f->ssid, f->pass, net)) netform_set_status(f, NETFORM_JOINING, ESP_OK);
        else netform_set_status(f, NETFORM_FAILED, ESP_ERR_NO_MEM);
        break;
    }
    default:
        break;
    }
    return r;
}
