# feckless_shim_import

Import of the owner's saved Wi-Fi networks from an alternate launcher
(bmorcelli/Launcher, "M5Launcher") installed on the same board, so an app
started by that launcher finds its networks already saved and connects
without the owner typing them again.

It runs on the **shim** side — the app's standalone `.bin`, which is what a
launcher boots — not in the sandboxed app, because it reads another
firmware's flash partition, decrypts with a vendored AES-128-CBC, and
parses that launcher's `config.conf`. None of that is reachable across the
feckless ABI. The app later finds the networks in
`feckless_network_handler`'s credential store and never sees this code.

`feckless_shim_import_launcher_wifi(nvs_ns)` does nothing unless an
alternate launcher booted this from a table slot
(`feckless_launcher_kind() == FECKLESS_LAUNCHER_SLOT`), no network is saved
yet, and it has not already run to a conclusion. It recovers the launcher's
build-time key at run time rather than storing a captured copy (which would
break on key rotation): every printable run in the launcher's firmware
image is tried, and the right one decrypts a `config.conf` entry to valid
PKCS#7 over printable text.

Recovered passphrases are written through `wifistore_save()` exactly as the
portal's verified ones are. Open networks are skipped. **Nothing here joins
a network or logs a passphrase**, on success or failure.

This component is for the owner migrating their own credentials between two
firmwares on their own device; it is not a network tool and reads only this
board's own flash.

SPDX-License-Identifier: MIT
