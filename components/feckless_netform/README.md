# feckless_netform

Adding a Wi-Fi network on the Tab5's own screen, no phone: the scan as a
list, the password typed on `feckless_keyboard`, joined and saved through
`feckless_network_handler`. Lifted from Defeatist (its u-defeatist-0048)
in feckless-libs 9035.

```c
#include "netform.h"

static netform_t nf;                        /* static: about 3 KB */

netform_set_language("fr");                 /* en es fr it ja pt zh-CN */
netform_open(&nf, 0, 0, gfx_w(), gfx_h(), NULL);   /* NULL: default colours */

/* each pass of the UI loop */
if (netform_poll(&nf)) redraw = true;
if (redraw) netform_draw(&nf);

/* a tap */
if (netform_touch(&nf, x, y) == NETFORM_CLOSE) leave_the_form();
```

`netform_touch` starts scans and joins on a short task of their own
(`wifiadd.h`), so the UI task never waits on the radio; `netform_poll`
brings the results back. A join that works is saved with
`wifistore_save()`, exactly as it joined -- the derived PSK on a WPA2
network, the passphrase where WPA3 needs it (`netcheck.h`).

Open networks are refused: wifistore has nowhere to keep "no password".

The form itself (`netform_fit` ... `netform_done`) owns no task or radio;
an app that wants its own glue can drive it directly, as Defeatist's
panel did.

In a box the radio calls are the ABI's network section: an app needs
`feckless_abi_require_network` and the section in its manifest.

## Test

    make -C components/feckless_netform/test

`netformtest` (the form, drawn by the real gfx.c, 66 checks) and
`texttest` (the word table against the source, every language with the
same printf conversions; `netcheck`), under ASan and UBSan; `warn`
compiles every source at -O2 with -Werror.
