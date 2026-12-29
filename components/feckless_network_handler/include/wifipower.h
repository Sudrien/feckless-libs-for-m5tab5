/*
 * wifipower.h -- how hard the Wi-Fi radio may sleep, from how much this
 * station is saying and being told. 9041.
 *
 * Every mode here keeps the association: the access point holds a sleeping
 * station's frames until it wakes for a beacon. What a deeper one costs is
 * time -- the first frame of something new waits for that beacon -- and,
 * when much is coming, throughput. So:
 *
 *   BUSY    awake: a download. It is over sooner, and then all of it sleeps.
 *   NORMAL  wakes for each DTIM beacon, which is ESP-IDF's own default and
 *           was the only mode before this. A radio station is this.
 *   QUIET   wakes for one beacon in three (the station config's listen
 *           interval as it is left, 0): nothing has been said for a minute.
 *           What comes first then waits up to 0.3 s, and ends it.
 *
 * QUIET sleeps through some DTIMs, and the broadcasts sent after them are
 * lost: the ARP and mDNS questions a phone asks before it can open this
 * device's page (ESP-IDF's Wi-Fi guide says so of its maximum mode). So it
 * is never used while a page is served. This station's own requests need
 * none of them. An access point of our own is always BUSY: it has no
 * beacon to sleep to.
 *
 * Only frames to or from this station are counted. A network is never
 * silent -- ARP, mDNS, SSDP -- and none of that is anybody using this.
 *
 * NO FREERTOS AND NO ALLOCATION: wifi.c counts and calls, and the rule is
 * test/wifipowertest.c's.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum { WIFIPOWER_NORMAL, WIFIPOWER_BUSY, WIFIPOWER_QUIET } wifipower_mode_t;

/* 400 kbit/s: above a radio station's 320, well below what a download
 * reaches on this link (Defeatist 8036: 1.7 Mbit/s and up). */
#define WIFIPOWER_BUSY_BPS   (50 * 1000)
#define WIFIPOWER_BUSY_MS    (5 * 1000)     /* this long below it, and it is over */
/* In one look. A keepalive and its answer are two; a request is more. */
#define WIFIPOWER_FRAMES     3
#define WIFIPOWER_QUIET_MS   (60 * 1000)

typedef struct {
    wifipower_mode_t mode;
    uint32_t slow_ms;           /* since it was last busy */
    uint32_t still_ms;          /* since anything was said */
} wifipower_t;

/* The bytes and frames to and from this station in the last `ms`; whether
 * this is an access point as well, and whether others open pages here. */
static inline wifipower_mode_t wifipower_step(wifipower_t *p, uint32_t bytes, uint32_t frames, uint32_t ms, bool ap, bool serving)
{
    if (!ms) return ap ? WIFIPOWER_BUSY : p->mode;
    const bool fast = (uint64_t)bytes * 1000 / ms >= WIFIPOWER_BUSY_BPS;
    const bool said = frames >= WIFIPOWER_FRAMES;
    p->slow_ms = fast ? 0 : p->slow_ms > UINT32_MAX - ms ? UINT32_MAX : p->slow_ms + ms;
    p->still_ms = said ? 0 : p->still_ms > UINT32_MAX - ms ? UINT32_MAX : p->still_ms + ms;
    if (fast) p->mode = WIFIPOWER_BUSY;
    else if (p->mode != WIFIPOWER_BUSY || p->slow_ms >= WIFIPOWER_BUSY_MS)
        p->mode = p->still_ms >= WIFIPOWER_QUIET_MS && !serving ? WIFIPOWER_QUIET : WIFIPOWER_NORMAL;
    return ap ? WIFIPOWER_BUSY : p->mode;
}
