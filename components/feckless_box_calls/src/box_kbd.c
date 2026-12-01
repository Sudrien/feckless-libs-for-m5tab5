/* SPDX-License-Identifier: MIT
 *
 * A USB keyboard for a boxed app (9020): feckless_drivers' kbd.h, answered.
 *
 * kbd.c is its own USB host client and queues key events (9019). The box's
 * kbd_init() registers it, once and for good: usbhost.c takes a class
 * before or after the port is up, cycling VBUS for a late one, so it does
 * not matter whether the launcher or the app started the port. kbd_get()
 * waits on kbd.c's queue in slices, as box_rtos.c's queue waits do, so an
 * app that is being stopped is not held in a host call; the event is
 * written to the app's kbd_event_t, which has the one layout on both
 * sides. kbd_present(), kbd_apple() and kbd_ascii() are kbd.c's answers.
 *
 * At the app's end the queue is emptied, so the next app is not handed a
 * key the last one was typed. The client stays registered, as hid.c does.
 */
#include <string.h>

#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "feckless_umode_load.h"
#include "kbd.h"

#include "box_calls_priv.h"

#define SLICE_MS    100                     /* box_rtos.c's */

static bool s_registered;
static esp_err_t s_init_err;

static TickType_t slice_of(TickType_t left)
{
    TickType_t s = pdMS_TO_TICKS(SLICE_MS);
    if (s == 0) s = 1;
    return left < s ? left : s;
}

/* () -> esp_err_t: locked, so two threads cannot register it twice */
H(c_kbd_init)
{
    (void)w; (void)a;
    if (!s_registered) {
        s_init_err = kbd_init();
        s_registered = s_init_err == ESP_OK;
    }
    *ret = (uint32_t)(s_registered ? ESP_OK : s_init_err);
    return true;
}

/* (kbd_event_t *, ticks) -> bool: unlocked, it waits */
H(c_kbd_get)
{
    *ret = 0;
    if (!s_registered || !ok_ptr(w, a[0], sizeof(kbd_event_t))) return true;
    TickType_t left = (TickType_t)a[1];
    for (;;) {
        const TickType_t s = slice_of(left);
        kbd_event_t ev;
        if (kbd_get(&ev, s)) {
            memcpy((void *)(uintptr_t)a[0], &ev, sizeof ev);
            *ret = 1;
            return true;
        }
        if (feckless_umode_app_stopping(feckless_umode_app_loaded())) return true;
        if (left == portMAX_DELAY) continue;
        left -= s;
        if (left == 0) return true;
    }
}

H(c_kbd_present) { (void)w; (void)a; *ret = s_registered && kbd_present() ? 1 : 0; return true; }
H(c_kbd_apple)   { (void)w; (void)a; *ret = s_registered && kbd_apple() ? 1 : 0; return true; }

/* (usage, mods, caps) -> char */
H(c_kbd_ascii)
{
    (void)w;
    *ret = (uint32_t)(uint8_t)kbd_ascii((uint8_t)a[0], (uint8_t)a[1], a[2] != 0);
    return true;
}

const feckless_umode_call_t box_kbd_calls[] = {
    FN(kbd_init), FNU(kbd_get), FNU(kbd_present), FNU(kbd_apple), FNU(kbd_ascii),
};
const uint32_t box_kbd_calls_n = sizeof box_kbd_calls / sizeof box_kbd_calls[0];

void box_kbd_end(void)
{
    if (!s_registered) return;
    kbd_event_t ev;
    while (kbd_get(&ev, 0)) { }
}
