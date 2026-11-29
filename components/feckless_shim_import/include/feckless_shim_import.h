/*
 * feckless_shim_import.h -- import of saved Wi-Fi networks from an
 * alternate launcher (bmorcelli/Launcher, "M5Launcher") that shares this
 * board, so an app started by it finds the owner's own networks already
 * saved. Runs on the shim's side (the app's standalone .bin), not in the
 * boxed app. (u-feckless-0089, from defeatist's shim_import.c/8068.)
 *
 * WHY THE SHIM, NOT THE APP
 *
 * It reads another firmware's flash partition, decrypts with a vendored
 * AES, and parses Launcher's config.conf -- none of which an app on the
 * feckless ABI could name. The firmware a launcher actually boots is the
 * shim (the standalone .bin that embeds the ELF), so the shim does it,
 * once, before the app runs; the ELF finds the networks already in NVS
 * (feckless_network_handler's wifistore) and never knows. Under Avoidant's
 * ELF mode no shim runs, and Avoidant has its own import.
 *
 * WHEN IT RUNS
 *
 * feckless_shim_import_launcher_wifi() is called before the radio is
 * started, and does nothing -- reads nothing from flash -- unless ALL of:
 *   - feckless_launcher_kind() is FECKLESS_LAUNCHER_SLOT (booted from a
 *     launcher's table slot, as M5Launcher boots a firmware);
 *   - no network is saved yet (wifistore_count() == 0), so it never
 *     overwrites a list the owner built;
 *   - it has not run to a conclusion before (a u8 "limport" in the app's
 *     NVS namespace).
 * No card, or no config.conf on it, is not a conclusion: it retries the
 * next boot. Anything past that point is, whether it imported or could not
 * recover the key, because the scan is seconds of flash reads that the
 * same card would repeat for the same answer.
 *
 * WHY IT IS NOT A STORED KEY
 *
 * Launcher encrypts config.conf's passwords with a build-time key
 * (AES-128-CBC, a fixed IV "LauncherWifiKey!"), injected from a CI secret
 * and therefore not in Launcher's source. Hard-coding a captured value
 * would silently stop working the day that secret is rotated. So the key
 * is RECOVERED at run time: every printable run in Launcher's own firmware
 * image is a candidate, and the right one is the one whose decryption of a
 * config.conf entry yields valid PKCS#7 over printable text. That oracle
 * needs no known plaintext and survives rotation. See the .c.
 *
 * WHAT IT WRITES
 *
 * Recovered passphrases go through wifistore_save(ssid, secret, is_psk)
 * exactly as the portal's verified ones do -- is_psk=false for an 8..63
 * passphrase, is_psk=true for a 64-hex value. Open networks are skipped: a
 * credential store has nothing to hold for them. NOTHING here joins a
 * network or logs a passphrase.
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Needs: NVS up (nvsh_init), wifistore_init(nvs_ns) done, the card
 * mounted. Does not need the radio. Blocks for as long as the scan takes
 * (seconds, once); call it from the boot task, not a UI task.
 *
 * Returns the number of networks saved (0 when it did nothing or found
 * none). nvs_ns is the namespace wifistore was given.
 */
int feckless_shim_import_launcher_wifi(const char *nvs_ns);

#ifdef __cplusplus
}
#endif
