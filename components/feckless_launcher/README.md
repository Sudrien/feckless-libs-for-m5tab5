# feckless_launcher

Is a launcher above this firmware, and the way back to it.

A standalone app's `.bin` (the shim that embeds and loads the app's ELF),
or a launcher itself, asks `feckless_launcher_present()` /
`feckless_launcher_kind()` whether it was started by a launcher, and calls
`feckless_launcher_exit()` to return to it.

Two ways of being run by a launcher are recognised, from three facts about
the partition table (`feckless_launcher_decide()`, host-tested in `test/`):

- **In a slot of the launcher's table** — a factory app exists and is not
  the one running (Avoidant's `app2`, M5Launcher's OTA slots). To return,
  choose the factory slot for the next boot and restart.
- **An ELF the launcher loaded** — the board is the launcher's and so is
  the running (factory) partition, with Avoidant's `app2` beside it. To
  return is only to restart.

A firmware flashed on its own (the Arduino `app0`/`app1` layout, no
factory) has no launcher.

`feckless_launcher_before_restart()` is weak and empty; a boxed app, which
cannot restart the board itself, overrides it to record the wish and let
the box end.

`esp_ota`/`esp_partition` are private dependencies: the header exposes only
an enum and plain types, so a boxed ELF that includes it compiles against
nothing of theirs and resolves the calls against its own faked partition
table at link time.

SPDX-License-Identifier: MIT
