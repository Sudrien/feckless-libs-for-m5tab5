# feckless_console

Line commands on the Tab5's USB-C port, and files to the microSD card or a
USB drive by YMODEM and YMODEM-G: Avoidant's console, for any firmware
(9030). Avoidant runs it with its own `install`, `boot` and `reboot`
added; an app's standalone `.bin` can run it beside the app it boxes, so
files reach the card while the app runs (Errant Moving Map's maps).

```c
#include "feckless_console.h"

static const fcon_config_t con = {
    .title     = "Errant Moving Map v1.2",
    .log_level = FCON_LOG_KEEP,      /* or ESP_LOG_WARN for a quiet port */
    .core      = 0,
};
fcon_start(&con);                    /* after storage_init() */
```

The commands are in `include/feckless_console.h`: `version` (whose
answer has `CONSOLE feckless <n>` for a host to know the command set by),
`whoami`, `echo`, `help`, `vols`, `ls`, `df`, `rb`, `sha256`, `rm`,
`mkdir`, and `EVENT` lines when a volume comes or goes. A firmware adds
its own in `fcon_config_t.cmds`, and a lock taken around every command
that touches a volume.

`rb [-f] [-g] <dir>` receives a YMODEM batch, anything `sz --ymodem`,
Tera Term, ExtraPuTTY or Avoidant's web flasher sends. During a
transfer the port is read from the USB-Serial/JTAG's hardware FIFO, not
through the driver, so USB's own flow control holds a YMODEM-G sender
while the card is busy (the driver would drop the bytes). Each file is
written through `storage_writer_*` as `<name>.part` and renamed when it
is whole; the logs are off from before `READY` to the end.
`sha256 <path>` reads a file back, for comparing with the sender's.

`fcon_xfer_get()` says what is being written, for a firmware's screen.

## Tests

    make -C components/feckless_console/test

`fcon_path()`, and the receiver (`src/ymodem.c`, with a stdio stand-in
for the card writer) against lrzsz's `sz`: YMODEM and YMODEM-G, a batch,
an empty file and one over 1 MB, `-f`, and a transfer cut partway. Needs
`sz` (`apt install lrzsz`).
