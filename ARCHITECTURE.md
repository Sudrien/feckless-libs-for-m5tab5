# ARCHITECTURE.md

What the feckless libraries are, and why they got that way. The rules
for writing a patch are in `CLAUDE.md`; this file is the record.
Entries are in the order they were written. Where a later one
contradicts an earlier one, the later one is what happened.

## Before this repository

Four repositories, each with its own tag: feckless-drivers-for-m5tab5,
feckless-graphics-handler-for-m5tab5, feckless-storage-handler-for-m5tab5
and feckless-abi-for-m5tab5. Most of the drivers and the graphics
handler came out of defeatist-music-player-for-m5tab5; the ABI pinned
the other two at exact tags. Every change crossed repositories: a fix in
a library, its tag, the ABI's tag naming it, then a lock bump in each
app. feckless-graphics-handler v0.2.8 was tagged without the change it
was for, and cost a round on a Tab5 (Duplicitous's 0024). Their
histories stay in the archived repositories.

## The 0000 series, toward v0.1.0

- **0001** The repository: README, LICENSE, CLAUDE.md, this file.
- **0002** feckless_drivers, imported unchanged from
  feckless-drivers-for-m5tab5 v0.5.10 (dad9e7a) into
  `components/feckless_drivers`.
- **0003** feckless_graphics_handler, imported unchanged from
  feckless-graphics-handler-for-m5tab5 v0.2.9 (2c869be).
- **0004** feckless_storage_handler, imported unchanged from
  feckless-storage-handler-for-m5tab5 77df253: v0.1.0, which every app
  pins, and the rename to `-for-m5tab5` after it, which changed only
  names and urls.
- **0005** feckless_abi, imported unchanged from feckless-abi-for-m5tab5
  v0.2.5 (94a9206).
- **0006** One release: every manifest at 1.0.0 with this repository's
  url, siblings by name only. feckless_abi's manifest no longer pins the
  drivers and the graphics handler by their old git urls; the app names
  each component at the same tag, and feckless_abi's CMakeLists.txt
  fails the build when a sibling's version is not its own. The
  usb_host_uac pin moves from feckless_abi to feckless_drivers, which
  requires it. READMEs' install snippets name the new url and `path:`.
  No code changes: exports.txt's names are as they were, so it is ABI v1
  still, and an app built against feckless-abi v0.2.5 loads on a
  launcher built from this.
- **0007** Workflows: the tag workflow, from the storage handler's,
  setting all four manifests' versions at once; and the host tests on
  every push, with a check that the four versions are one. Run here:
  micpcmtest 1470 checks, the graphics handler's 922, no failures.
- **0008** Built: 0006 under Duplicitous. Duplicitous's m5tab5/ at
  its main, with ESP-IDF release/v6.1 (9a97f6c, the build Lothesome's
  log shows), `IDF_COMPONENT_MANAGER=0` and these four components plus
  the registry ones' sources from GitHub as EXTRA_COMPONENT_DIRS: built,
  no errors. Its own manifest was not changed for it, which the manager
  being off makes moot; moving it here is Duplicitous's patch. With
  feckless_drivers' manifest set to 1.0.1, configure stopped at
  `feckless_abi: feckless_drivers is 1.0.1, feckless_abi is 1.0.0`.
  Not run on a Tab5.
  Tagged v0.1.0; the tag workflow set every manifest to 0.1.0 (e6ddd3d).
  0006's 1.0.0 was a guess at the version, not the version.

## The 2000 series, toward v0.2.0

- **2001** The docs at v0.1.0: the install snippets, the history notes
  and exports.txt's comment said v1.0.0. CLAUDE.md's numbering opens
  this series, numbered as the apps' are.
- **2002** feckless_network_handler, imported unchanged from
  feckless-network-handler-for-m5tab5 v0.2.2 (e4ef6e5), which aimless
  and defeatist pin, into `components/feckless_network_handler`. It
  requires none of the other four.
- **2003** feckless_network_handler on the one version: its manifest at
  0.1.0 with this repository's url, so the next tag sets it with the
  rest; its README's snippet at `path:` and v0.2.0, the first tag that
  has it; the README's table and CLAUDE.md name five components; its
  host tests in test.yml. No code changes. Run here: the network
  handler's host tests, 46 checks, and the drivers' and graphics
  handler's as before, no failures. Not built for the P4: its code is
  v0.2.2's, which aimless builds.
- **2004** feckless_camera, imported unchanged from
  feckless-camera-for-m5tab5 v0.1.0 (44ad3dc), which Unprofitable
  Mahjong pins, into `components/feckless_camera`. It takes the I2C bus
  as an argument (`camera_init(tab5io_bus())`) and requires no other
  component; esp_video and what it brings stay out of any build that
  does not name it.
- **2005** feckless_camera on the one version: its manifest's url is
  this repository's (its version was already 0.1.0); its README's
  snippet at `path:` and v0.2.0; the README's table and CLAUDE.md name
  six components, and the README says what it needs at run time -- the
  bus, lcd_init() first, and on P4 silicon before v3 an esp_ipa the app
  supplies. No code changes; no host tests to run. Not built here:
  esp_video 2.5.0 and what it brings were not fetched. Its code is
  v0.1.0's, as Mahjong builds it.
  Tagged v0.2.0 (2edea9f). The apps moved to it: Duplicitous 0030,
  Lothesome 0047, Mahjong's, Aimless 0040, Defeatist 8060 (Aimless 0039
  and Defeatist 8059 first moved their firmware into m5tab5/). Those
  builds, with ESP-IDF release/v6.1 and the component manager off, are
  the first P4 builds of feckless_network_handler (Aimless 0x1bef10
  bytes, Defeatist 0x2ec3d0) and feckless_camera (Mahjong 0x13ffa0, with
  esp_video 2.5.0) from this repository. None yet on a Tab5.

## The 3000 series, toward v0.3.0

- **3001** CLAUDE.md opens this series, and says what 1.0.0 waits on now
  that every library is here. feckless_camera's README links its
  siblings in this repository, not their archived ones.
- **3002** fatfs: ESP-IDF's fatfs with exFAT, as a component of its own
  name, so it stands in for IDF's (a component added later overrides
  one of the same name; managed components come after IDF's). At
  configure time its CMakeLists.txt copies the installed IDF's
  components/fatfs into the build directory, runs tools/patch_fatfs.py
  over the copy, and includes IDF's CMakeLists.txt from it with
  COMPONENT_DIR pointing there; its Kconfig sources IDF's, and its
  project_include.cmake includes IDF's. patch_fatfs.py is Defeatist's
  tools/enable_exfat.sh's three edits, moved into Python unchanged: on
  release/v6.1's FatFs its output is byte for byte the script's.
  CONFIG_FECKLESS_FATFS_EXFAT=n (default y) builds IDF's unpatched, in
  place of TAB5_NO_EXFAT. CI patches v5.5.5's and release/v6.1's FatFs
  from a sparse clone. Built in Duplicitous with ESP-IDF release/v6.1,
  the component manager off, its cmake/exfat.cmake and components/fatfs
  taken out: `fatfs (feckless): exFAT, from .../components/fatfs`, ff.c
  compiled from build/feckless_fatfs, libfatfs.a with create_xdir,
  load_xdir_checked and a weak ff_tab5_bad_entry that the storage
  handler's replaces; duplicitous.bin 0x135040 bytes, 16 more than with
  its own copy. With the option off: IDF's ff.c, no exFAT, 0x132770.
  The same with ESP-IDF v5.5.5: `fatfs (feckless): exFAT, from
  .../idf55/components/fatfs`, that IDF's FatFs patched and built,
  0x138880 bytes -- one component, two IDFs' FatFs. Not on a Tab5.
- **3003** usb_host_msc, imported unchanged from Defeatist's
  m5tab5/components/usb_host_msc (c4be9ad): Espressif's 1.3.0 with
  Defeatist's 5035 and 6031 (transfers cut to what the Tab5's DMA memory
  can give), each marked "Vendored change". Identical to Duplicitous's
  copy. Apache-2.0, with its LICENCE.
- **3004** usb_host_msc on the one version: its manifest at 0.2.0 with
  this repository's url, so the tag sets it with the rest, saying in a
  comment it was modified from Espressif's 1.3.0; esp-usb's url and
  repository fields go with that. feckless_storage_handler warns at
  configure time when the usb_host_msc it gets is not this one. The
  READMEs say to name it; CLAUDE.md says eight components. No code
  changes.
- **3005** usb_host_uac, imported unchanged from Defeatist's
  m5tab5/components/usb_host_uac (c4be9ad): Espressif's 1.5.0 with
  Defeatist's 5026 (stop once), 5032 and 6062 (its rings in PSRAM,
  freed as made), each marked "Vendored change" in uac_host.c.
  Apache-2.0, with its LICENSE.
- **3006** usb_host_uac on the one version: its manifest at 0.2.0 with
  this repository's url, a comment saying it was modified from 1.5.0.
  feckless_drivers' manifest no longer pins espressif/usb_host_uac 1.5.0
  -- both at once would be two components for one name -- so every
  project on the drivers names usb_host_uac from here; the drivers warn
  at configure time when the one they get is not this one. The READMEs
  and CLAUDE.md say so. No code changes. Built: Duplicitous with
  ESP-IDF release/v6.1 and the component manager off, its own
  components/usb_host_msc, components/fatfs and cmake/exfat.cmake taken
  out, with fatfs, usb_host_msc and usb_host_uac from here: no warning,
  duplicitous.bin 0x135330 bytes. With its own usb_host_msc put back,
  configure warned `feckless_storage_handler: usb_host_msc is
  .../components/usb_host_msc, not feckless-libs'`. Not on a Tab5.
  esp_ipa, Mahjong's fixed copy, is not brought in: esp_video requires
  espressif/esp_ipa 2.4.0 from the registry, and a git dependency of
  the same name is not known to override that -- a project's own
  components/esp_ipa does. Mahjong keeps its copy until a registry
  esp_ipa has the less-than-v3 libraries.
- **3007** feckless_abi: sections. Some exports are not every
  launcher's to give -- storage, for one: Lothesome's standalone .bin is
  a launcher for its own ELF and links none. A section is a list of its
  own, sections/<name>.txt, with an "@symbol" of its own, given by a
  component feckless_abi_<name> that a launcher links only if it has
  what it exports. feckless_abi_run() registers each section's table,
  found through a weak reference, beside the core one. abicheck.cmake
  reads every section: an app's import may be in exports.txt or a
  section's list, and an app taking a section's names must refer to its
  symbol, so a launcher without the section refuses the app by that
  name. The table writer moved into cmake/abitable.cmake, shared with
  the sections; the core table it writes has the same entries as before
  (one declaration more). No names added to v1: still ABI v1, and an
  app built before this loads on a launcher built after, and the other
  way round. Built: Lothesome with ESP-IDF release/v6.1 and the
  component manager off, `feckless_abi: 85 symbols, all in
  feckless_abi_v1`, as before.
- **3008** The storage section: feckless_abi's sections/storage.txt and
  the component feckless_abi_storage, which a launcher links to give it
  -- feckless_storage_handler's API but its two inits, ff.h's calls but
  f_mount, f_mkfs and f_fdisk, and libc's and POSIX file I/O, 92 names
  under feckless_abi_storage_v1. It requires feckless_abi, the storage
  handler and fatfs; WHOLE_ARCHIVE, since only feckless_abi_run()'s
  weak reference names its table. Both sides are held to one FatFs
  configuration -- this repository's fatfs with exFAT, long names,
  UTF-8, 4096-byte sectors, a per-file cache in a dynamic buffer, no
  fast seek, no locks -- since an app's FIL, FF_DIR and FILINFO are laid
  out by its own build. Built with ESP-IDF release/v6.1 and the
  component manager off: Duplicitous linking it, every name resolved,
  0x137280 bytes (0x1f50 more); a test app taking fopen, fgets, f_open,
  f_close and storage_present, `feckless_abi: 9 symbols, all in
  feckless_abi_v1 + feckless_abi_storage_v1`; the same without
  feckless_abi_require_storage(), refused and the ELF deleted (`takes
  names from the storage section but does not refer to
  feckless_abi_storage_v1`); with f_mkfs, refused as outside the ABI;
  with CONFIG_FECKLESS_FATFS_EXFAT=n and CONFIG_FATFS_FS_LOCK=4,
  refused at configure, naming both. Not on a Tab5.
  Tagged v0.3.0 (9806e21).

## The 4000 series, toward v0.4.0

- **4001** CLAUDE.md opens this series; the README's example names
  v0.3.0, not v0.1.0.
- **4002** The launcher is Avoidant (Duplicitous until its 0032) and the
  map Errant Moving Map (Aimless until its 0042): the storage section's
  README and two comments in the network handler say so. Earlier
  entries keep the names they had. Comments and documentation only.
- **4003** feckless_nvs_handler: the NVS partition a value at a time.
  `nvsh_init()` brings it up once, erasing a partition that is full or
  of a newer format; `nvsh_get_*()`/`nvsh_set_*()` for blobs, strings,
  u8, u32 and i32, and erasing a key or a namespace, each opening,
  committing and closing for itself, so no `nvs_handle_t` crosses the
  API -- the shape an ABI section can export. From Unprofitable
  Mahjong's save.c, which used NVS directly. Built with ESP-IDF v6.1 and
  the component manager off, in Mahjong (its 0100): no warnings. Not on
  a Tab5.
- **4004** The nvs section: feckless_abi's sections/nvs.txt and the
  component feckless_abi_nvs -- feckless_nvs_handler's API but
  `nvsh_init()`, 13 names under feckless_abi_nvs_v1, the launcher
  bringing NVS up as it does the board. As the storage section:
  WHOLE_ARCHIVE, its table weak in feckless_abi_run(). Built with ESP-IDF
  v6.1 and the component manager off: Unprofitable Mahjong's ELF
  (its 0101) taking nine of them, `feckless_abi: 78 symbols, all in
  feckless_abi_v1 + feckless_abi_camera_v1 + feckless_abi_nvs_v1`, and
  its standalone .bin linking the section. Not on a Tab5.
- **4005** The camera section: feckless_abi's sections/camera.txt and
  the component feckless_abi_camera -- feckless_camera's whole API, six
  names under feckless_abi_camera_v1; `camera_init()` is the app's, as
  the board's inits are, and already a no-op the second time. The
  camera runs under the launcher's build, so the launcher carries its
  configuration; configure warns without the sensor and the ISP's
  controller. Built as 4004, in the same Mahjong build. Not on a Tab5.
- **4006** `__assert_func` and `rintf` in exports.txt, libc's and
  libm's: vendored libraries' assert() and rounding, quirc's and
  qrcodegen's in Unprofitable Mahjong's ELF, which they failed the
  check on. Names added, so a minor release: still ABI v1. Built as
  4004. Not on a Tab5.
  Tagged v0.4.0 (98d7852) before 4003-4006 were pushed, so they are in
  v0.4.1 (74a88d2), a point release.

## The 5000 series, toward v0.5.0

- **5001** CLAUDE.md opens this series. And 4003-4006 on a Tab5, with
  Unprofitable Mahjong (its 0100, 0101) at v0.4.1. Its standalone .bin,
  which links both sections and runs its embedded ELF: the board up
  from inside the ELF, `ui: resumed a saved game` (nvsh_get_blob()),
  `sc202cs: Detected Camera sensor PID=0xeb52` and `camera: sensor
  found, /dev/video0` at boot, and `camera: 1280x720 UYVY, 2560 bytes a
  line` when Scan a code opened. Then its .elf through Avoidant (its
  0035-0037): a game in progress restored after a reboot (NVS both
  ways), and a replay code read off the camera and decoded by quirc
  inside the ELF (4006's rintf and __assert_func). Documentation only.
- **5002** feckless_abi: 45 names more in the core list -- libc's
  (strspn, strdup, strftime, gmtime_r, time, gettimeofday, the ctype
  table...), libm's, libgcc's `__clzdi2`, FreeRTOS's stream buffers,
  static creation, priorities and multi-core critical sections, and
  `esp_fill_random`, `esp_rom_delay_us`, `esp_log_level_get` and heap
  reporting. What Spurious StarDict Reader, Errant Moving Map and
  Defeatist Music Player call that is neither a library of their own
  nor a section's: listed from each one's build with ESP-IDF v6.1, by
  the undefined symbols of its main and vendored components. Not
  `errno`, which is thread-local on IDF 6.1 and cannot be in the table
  (`__errno` is, already). Names added: still ABI v1. Built: Avoidant
  linking the table, every name resolved, 0x178100 bytes (0x30a0 more).
  Not built on 5.5.
- **5003** The storage section's version 2: fast seek. Both sides now
  build with CONFIG_FATFS_USE_FASTSEEK=y, so an app's FIL has a cltbl and
  it can map a large file's clusters (Errant's ffread.c, Spurious's
  sd_io_fatfs.c), and the section is feckless_abi_storage_v2. FIL is
  laid out differently, so a v1 app is refused by name before it runs;
  no app published so far takes storage. fprintf and vfprintf join the
  list. Built: Avoidant without the option, refused at configure
  (`CONFIG_FATFS_USE_FASTSEEK=y (FIL's cltbl, storage_v2)`); with it,
  0x1784a0 bytes, feckless_abi_storage_v2 in the link. Not on a Tab5.
  Tagged v0.5.0 (c6c4bc6).

## The 6000 series, toward v0.6.0

- **6001** CLAUDE.md opens this series, and says a new component starts
  at its siblings' version. Documentation only.
- **6002** feckless_abi: GPIO, UART and I2C devices in the core list,
  with reading partitions and the MAC -- 33 names, what Errant's GNSS,
  IMU and Launcher import call and every launcher links anyway. IDF 6's
  `uart_set_pin()` is a macro calling `_uart_set_pin6()`; feckless_abi.c
  supplies that on 5.5. Names added: still ABI v1. Built: Avoidant,
  0x17e160 bytes (0x5ca0 more, mostly the UART driver). Not on 5.5.
- **6003** feckless_network_handler: `wifi_psk()`, the WPA2 PSK for a
  passphrase -- PBKDF2-HMAC-SHA1, through PSA on Mbed TLS 4 and pkcs5 on
  3.6 -- from Defeatist's and Errant's wifijoin.c, so their ELFs need
  not reach Mbed TLS for it. Built in Errant (its 0043) with ESP-IDF
  v6.1, no warnings. Not on a Tab5.
- **6004** The network section: feckless_abi's sections/network.txt and
  the component feckless_abi_network -- the network handler's API
  (`wifi_init()` and `ethernet_init()` the app's), lwIP's sockets,
  esp_netif and esp_wifi_get_mac, the HTTP server with WebSockets, the
  HTTP client and the certificate bundle: 119 names under
  feckless_abi_network_v1, Errant's and Defeatist's, Mbed TLS and the
  HTTPS server aside. Both sides held to one configuration where an app
  lays out what the launcher reads: the URI length, WebSockets, the
  client's TLS options, IPv4 and IPv6. Built: Errant Moving Map as an
  ELF (its 0043), `feckless_abi: 212 symbols, all in feckless_abi_v1 +
  feckless_abi_network_v1 + feckless_abi_storage_v2`; its standalone
  .bin linking the section, 0x1edec0 bytes. Not on a Tab5.
- **6005** feckless_network_handler: `feckless_net_start()`, the network
  brought up by the board's owner, as storage is -- the saved networks,
  the USB configuration selector given `ethcfg_select()`, the owner's USB
  hook, `wifi_init()`, `ethernet_init()`, before the port comes up and
  powering nothing. `feckless_net_set_hooks()` may now be called after,
  for an app's policy: two buffers and an atomic pointer, and a NULL
  `usb_register_class` keeps the owner's. `wifi_init()` and
  `ethernet_init()` return at once the second time, so an app built
  before this still runs. Not exported: the network section gains only
  `feckless_net_started`, and stays network_v1. From Errant's RTL8152,
  which met no configuration selector because each app set its own:
  Errant's 0046 and Avoidant's 0043. Built: Errant as an ELF,
  `feckless_abi: 208 symbols` (its bring-up gone); Avoidant 0x21d180.
  Host tests pass. Not on a Tab5.
- **6006** feckless_network_handler: hooks set after a network is up
  catch up with it. *6005 on a Tab5*, Avoidant's 0043 with Errant's
  0046: `feckless_net: network up to be asked for: 0 saved networks,
  Ethernet registered` at boot, the Ethernet class installed before the
  port (`class driver eth installed`, then `VBUS on`), the RTL8152 asked
  for its CDC-ECM configuration (`0bda:8152: asking for configuration
  2`) and up on DHCP (`ecm: address 192.168.1.125 ... it is the default
  route`) before any app; Errant's .elf on it, an HTTPS request over
  the cable through the network section, answered (`range 0+127: HTTP
  404` -- the tile build it remembered is gone from the server). And no
  SNTP: the cable came up with no hooks, ntp_enabled() unanswered, and
  nothing asked again once Errant set its policy, so `no date yet (GNSS
  or SNTP)`. feckless_net_set_hooks() now starts SNTP if wanted, and
  calls online(), when a network is already up. Built: Avoidant.
  Not on a Tab5.

## The 7000 series, toward v0.7.0

- **7001** feckless_nvs_handler: `nvsh_migrate()`, a migration submitted
  as data. An app or firmware that moved its values between namespaces
  (Defeatist's 6006: three namespaces into one) wrote its own copy-and-
  erase, walking NVS with an iterator, which an ELF cannot. Now it hands
  over a table -- old namespace, key, type (blob, string, u8, u32, i32)
  -- and the new namespace: a key already there is kept, a key absent is
  skipped, an old namespace is erased whole once all its listed keys are
  copied or kept, and a failed copy leaves that namespace for the next
  call. Exported in the nvs section (a name added: nvs_v1 and ABI v1
  stand). Defeatist's nvsns.c (its 8066) is the first user and becomes a
  table. Built: `make -C components/feckless_nvs_handler/test` runs
  nvs_handler.c itself against an in-memory NVS under ASan and UBSan, 66
  checks: nothing to move writes nothing; the whole move; kept keys of
  any type; a first-listed key winning over a later namespace's; a
  failed write leaving its namespace and the next call finishing it; a
  key of another type than listed failing that namespace only; bad
  arguments refused before anything is touched. Not built against
  ESP-IDF (none in the session), not on a Tab5. Adds `heap` to the
  component's PRIV_REQUIRES for esp_heap_caps.h.
- **7002** feckless_abi: `esp_ota_set_boot_partition` in the core list.
  Defeatist's "exit to Launcher" sets the factory slot to boot and
  restarts when it runs from another slot, and only restarts when it is
  an ELF in the launcher's own (its 8067): one source for both, which
  needs the call named in the ELF though an ELF never makes it, because
  the build's check fails on any undefined symbol not in this list. A
  name added: still ABI v1, a minor release. Every firmware that builds
  the table already links `app_update` (feckless_abi requires it, 6002),
  so nothing to add to a launcher or a standalone shim. It lets an ELF
  choose the next boot slot, as it can already read the partitions and
  restart; the apps this loads are code the owner chose to run. Not
  built (no ESP-IDF in the session): exports.txt's format is one name a
  line, and the name is IDF's own `esp_ota_ops.h`. Not on a Tab5.
- **7003** feckless_abi: four names Defeatist's ELF leaves undefined,
  from a scan of what its main/ calls against exports.txt and the
  sections (no ESP-IDF in the session, so a scan of the source, not the
  linker's list): `esp_deep_sleep_start` (core: the sleep page),
  `heap_caps_check_integrity_all` and
  `heap_caps_register_failed_alloc_callback` (core: heapmap.c's
  diagnostics) and `httpd_resp_send_404` (network section, beside
  `httpd_resp_send_err`). Names added: ABI v1 and the network section's
  v1 stand. Each is a real function in its IDF header; none is a macro or
  an inline, which would not be undefined in an ELF and would be a name
  the launcher's table cannot take the address of. Left out on purpose,
  for the ELF build to settle (its undefined list is the authority, and
  a wrong name here breaks every launcher's link): `httpd_resp_sendstr`
  and `heap_caps_print_all_task_stat_overview` (could not tell a function
  from an inline), and the macros whose targets are exported already
  (`xSemaphoreTake` to `xQueueSemaphoreTake` and the rest of FreeRTOS,
  `inet_addr` to `ipaddr_addr`, `portENTER_CRITICAL`). Not built, not on
  a Tab5.

  The scan's other gaps need a decision, not a name: the audio codec
  (`esp_audio_simple_dec_*`, `esp_audio_dec_register_default`) and the
  hardware JPEG engine (`jpeg_new_decoder_engine`, `jpeg_alloc_decoder_mem`,
  `jpeg_decoder_get_info`, `jpeg_decoder_process`) are host singletons and
  want sections of their own, as camera has one; TLS (`httpd_ssl_*`,
  28 mbedtls and 13 psa names, certgen.c) wants either a section or
  linking mbedtls into the ELF, which would be a second copy beside the
  host's; `usb_serial_jtag_*` is the console setup, which belongs in the
  shim, not the ABI.
- **7004** feckless_image_handler: the pure half of image loading, moved
  from Defeatist. Image loading is generic enough for feckless -- every
  app that shows a picture asks the same questions, and an ELF on the
  ABI should not each carry its own JPEG, PNG, JPEG XL and GIF handling
  or its own claim on the one hardware JPEG engine -- so the whole of it
  is moving in stages: this patch is the part with no ESP-IDF in it;
  the decoders (the engine with its software fallback, PNG, JPEG XL),
  the fit-and-draw into gfx's framebuffer and an ABI section for them
  are the patches after it, and Defeatist's adoption of each comes last
  (its albumart.c keeps the ID3 and container parsing, the cover cache,
  the hashing and the keystone/offset taste; a cover is Defeatist's, a
  picture is feckless'). In this patch: `img_sniff()`/`img_mime()` (the
  magic bytes; was artformat.h's `artformat_sniff`/`_mime`, with
  `IMG_NONE/JPEG/PNG/JXL/GIF`), `img_jpeg_sof()` (was
  `artformat_jpeg_sof`; a truncated SOF0 still reads baseline with size
  0, as it did), `img_int_scale()` (was `art_int_scale` in albumart.c,
  with its 256-pixel bound), and `img_ico_is_ico()`/`img_ico_to_png()`
  (was icoimg.c, whole; a DIB or PNG entry out as a PNG whose deflate is
  stored blocks). Moved as they were, renamed only. `static inline` for
  the first four, `src/image_ico.c` for the icon, whose one IDF call is
  the allocator (PSRAM on the target). Version 0.6.2, as every sibling
  must be. Built: `make -C components/feckless_image_handler/test`
  runs the header and image_ico.c as they are under ASan and UBSan, 48
  checks: every format and its short, null and wrong-magic forms; the
  MIME types; the SOF walk for baseline, extended, progressive,
  arithmetic, SOS-before-SOF, no SOI, truncated and a bad segment
  length; the integer scale at its edges; an icon's 32-bit DIB
  converted and unwrapped again (CRCs, Adler-32, stored blocks, the
  pixels and their alpha), a 24-bit one, an embedded PNG copied
  unchanged, and the refusals (offsets and sizes past the end, a cursor,
  too large). Defeatist's own tests of these (arttest, which also runs
  its decoders) are unchanged until its adoption patch. Not built
  against ESP-IDF (none in the session), not on a Tab5. Nothing uses the
  component yet, so nothing links it.
- **7005** feckless_image_handler: the software decoders, moved from
  Defeatist's `components/stbjpeg` and `components/jxlimg`. stb_image
  (JPEG, which it reads progressive and at any sampling, and the first
  frame of a GIF) and J40 (JPEG XL) each decode to native RGB565,
  thinned by whole steps to the smallest size that covers the box,
  with a header read first (`img_stb_info`, `img_jxl_info`) and a peak
  estimate (`img_stb_peak_bytes`, `img_stb_gif_peak_bytes`,
  `img_jxl_peak_bytes`) so a caller can ask free memory before it
  asks for a picture. Moved as they were; renamed `stbjpeg_*` to
  `img_stb_*`, `jxlimg_*` to `img_jxl_*` and their enums likewise
  (`IMG_STB_OK`, `IMG_JXL_UNSUPPORTED`), in `feckless_image_stb.h` and
  `feckless_image_jxl.h`, `src/image_stb.c` and `src/image_jxl.c`. The
  two single-header libraries are fetched at configure time into
  `vendor/` (gitignored) by `cmake/vendored.cmake`: the same pins and
  SHA256s as Defeatist's (stb_image v2.30, J40 2270), the same
  `vendored_fetch()` with its error message pointed at this directory.
  Compile options carry over per source file: `-fwrapv` and upstream's
  warnings off for both, `-Os` and the RISC-V `int32_t` mismatches off
  for J40. Tests moved with their fixtures (small binaries, 164 KB; the
  patch is `format-patch --binary`): `stbjpegtest` (JPEG: baseline,
  progressive, SOF1, greyscale, thinning, the 5000x5000 header refused,
  truncation, and 9000 damaged files), `jxltest` (lossy, lossless,
  alpha, a container, split `jxlp` boxes; the four kinds J40 refuses,
  each kept so a newer J40 shows; the size header at 13 shapes; every
  file cut short), and `gifimgtest` (GIF87a, interlaced, transparent,
  animated; the PNG and pngle checks of Defeatist's arttest stay there
  until PNG moves). Built: `make -C components/feckless_image_handler/
  test` runs all four under ASan and UBSan -- 48, 9018, 35 and 105
  checks, no failures -- against stb_image.h and j40.h fetched at their
  pins (checked here against the SHA256s in this file). The three
  sources also compiled on the ESP_PLATFORM path (the allocator through
  heap_caps_*) against a stub header, at `-O2 -Wall -Wextra` with
  IDF's `-Wno-unused-parameter`. Not built against ESP-IDF (no IDF, and
  the registry is not reachable), not on a Tab5. Nothing links these
  yet: Defeatist keeps its own copies until its adoption patch, which
  also moves its gifstacktest (the stack the GIF decode needs, run on a
  thread of exactly that size) to these sources. Next in the
  component: PNG (pngle's streaming into a buffer), then the hardware
  JPEG engine with the fallback order, an `img_decode()` over all of
  them, and the draw and ABI section.
- **7006** feckless_image_handler: PNG, through pngle, to an RGB565
  buffer. Defeatist drew a PNG by streaming pngle's runs into the panel's
  framebuffer, fitted to the screen (its `albumart_draw_png()`), which
  knows the panel and cannot be shared; this is the same decode with a
  buffer for the destination, answering as `img_stb_decode_rgb565()` and
  `img_jxl_decode_rgb565()` do: `img_png_info()` (the IHDR, read
  directly), `img_png_peak_bytes()`, `img_png_decode_rgb565()`,
  `img_png_err_name()`, in `feckless_image_png.h` and `src/image_png.c`.
  pngle still streams, so the RGBA picture never exists (a 1400x1400
  one would be 7.8 MB); what is kept is the RGB565 result, thinned by the
  same whole-step nearest neighbour (the output pixel at (i, j) is the
  source pixel at (i*step, j*step), so a run from pngle paints the
  outputs whose source lies in it, and an Adam7 pass's coarse blocks are
  overwritten by the later exact ones). Three things differ from the old
  path, deliberately: a half-transparent pixel is blended over `bg`
  (JPEG XL's rule) where Defeatist drew it opaque; a fully transparent
  one is `bg` exactly, as it left the background; and the bound is
  `IMG_PNG_MAX_PIXELS`, 16 megapixels, in place of Defeatist's 100000 a
  side (which its scaler's 32-bit edge map needed, and which this has no
  edge map for). A truncated file gives the part that decoded and
  `IMG_PNG_OK`, as it did. Memory is the change to know: where the old
  path held nothing but the framebuffer, this holds the thinned result --
  a 1400x1400 cover into a 720 box is 3.9 MB of PSRAM, once, like the
  JPEG path. pngle and miniz are fetched at configure time into `vendor/`
  at Defeatist's pin (b1c6819), each file checked against its SHA256, by
  the same `cmake/vendored.cmake`; miniz.c compiles once as a source, as
  its one-line miniz.h shim intends. Tests: `pngimgtest` -- Defeatist's
  arttest PNG cases moved (RGB, RGBA, palette, palette with tRNS, grey,
  grey with alpha, 16-bit, Adam7), every file cut at every length, the
  blend against two backgrounds, thinning at steps 2, 1 and 5 (and the
  interlaced file at 3), the refusals (junk, junk after the signature,
  empty, NULL, a 5000x5000 and a 0x0 header) and 8000 damaged files; two
  fixtures from `test/gen_png_fixtures.py` (1500x1000, and a 2x1 for the
  blend). `stbjpegtest` gains Defeatist's arttest JPEG cases on its
  fixtures (baseline 4:2:0 and 4:4:4, progressive, greyscale, EXIF ahead
  of the SOF: the SOF walk, the quadrants, every prefix). Built: all
  five tests under ASan and UBSan -- 48, 9827, 35, 9347 and 105 checks,
  no failures (pngle's and miniz's own alignment and shift reports are
  masked as Defeatist's arttest masked them). image_png.c compiled on
  the ESP_PLATFORM path against a stub heap header, and pngle.c and
  miniz.c at `-O2 -Wall` with upstream's warnings off. Not built against
  ESP-IDF, not on a Tab5. Nothing links it yet; Defeatist's arttest
  keeps its PNG cases until its adoption patch deletes them with the
  rest.
- **7007** feckless_image_handler: `img_decode()`, one entry for every
  format, with the decoders behind an `img_ops_t` table. This is the
  order Defeatist's `albumart_draw()` followed and could only test on the
  board: a baseline JPEG goes to the hardware engine if it is ready, its
  header can be read, and the largest PSRAM block holds the MCU-padded
  result (stride is the padded width; there is no scaler); otherwise to
  TJpgDec from the smallest scale that covers the box; and only when
  TJpgDec refuses the format (`IMG_ERR_FAILED`), to stb_image. TJpgDec
  running out of memory stays `IMG_ERR_NO_MEM`, since stb needs more.
  A progressive JPEG goes to stb_image alone; any other SOF is
  `IMG_ERR_UNSUPPORTED`, with the marker in `img_pic_t`. GIF, PNG and JXL
  are refused before they start if PSRAM cannot hold their peak (JXL's
  includes its 24 KB stack), and `bg` is handed to those that blend.
  `img_pic_t.decoder` names who produced the picture, and `skipped` why a
  faster one was passed over. Every software decode is bracketed by
  `soft_begin`/`soft_end` (Defeatist drops to idle priority there); the
  hardware path is not. Deliberate change: a hardware failure to read
  the header or to allocate now falls back to software, where Defeatist
  gave up. A hardware buffer whose size or stride is not the padded one
  is freed and reported `IMG_ERR_FAILED`, not drawn sheared. The
  ESP backends (7008) fill the table; `decodetest` fills it with fakes:
  60 checks under ASan and UBSan, covering each step of the order, the
  memory refusals, NULL backends, and the pad and first-scale arithmetic.
- **7008** feckless_image_handler: the ESP backends for `img_decode()`,
  `feckless_image_esp.h` and `src/image_esp.c`: `img_esp_init()` (the
  hardware JPEG engine, made once and kept, as `albumart_init()` did) and
  `img_esp_ops()`. Moved from Defeatist's `albumart.c` with their reasons:
  the engine's DMA input and output buffers from `jpeg_alloc_decoder_mem()`
  (output padded to the MCU grid, the stride the padded width), BGR
  `rgb_order` and BT.601 stated (the byte scramble, not a colour order);
  TJpgDec through `esp_jpeg` with the 8 KB internal work buffer supplied
  (1104) and the scale ladder from `img_tjpgd_first_scale()`, not byte
  swapped; stb_image, pngle and J40 with their errors mapped onto
  `img_err_t`; GIF (`IMG_GIF_STACK`) and JXL (`IMG_JXL_STACK`) on a PSRAM
  stack with a static internal TCB, at idle priority (6147), and
  `soft_begin`/`soft_end` as the idle-priority drop (5093). New
  requirements: the component now REQUIRES `esp_driver_jpeg` and a
  manifest dependency on `espressif/esp_jpeg ^1.3.1` (a re-resolve of the
  project's lock), and a project must set `CONFIG_JD_USE_SCALE=y`. Not
  carried over: Defeatist's per-cover hash logging, which was a
  diagnosis of one reproducible file. Compile-checked against stubs with
  `-Wall -Wextra -Werror`; the engine, the stacks and the colour order
  are verified only on the board. The draw step and the ABI section
  follow.
- **7009** feckless_image_handler: fit to a box, `feckless_image_fit.h`
  and `src/image_fit.c`: the arithmetic of Defeatist's `blit_cover()`
  without the panel in it. `img_fit_size()` gives the size a picture takes
  in a box (cross-multiplied fit, both directions, never below 1x1) and
  the whole-number scale `k` when `img_int_scale()` chose one;
  `img_fit_draw()` writes it, nearest neighbour on a 16.16 step, exact
  blocks for a whole-number scale (5088), a memcpy when the step is 1.0,
  and the source's `stride` honoured (the hardware's MCU padding is never
  read). Where the result sits is the caller's: Defeatist keeps its
  `art_place()` offset, keystone and its blit, and calls
  `img_fit_draw(&pic, fb + dy * fbw + dx, fbw, cw, ch, k)`. This is why
  there is no gfx dependency and no ABI call for drawing: an app that
  writes a framebuffer it owns needs the function, not the host's panel.
  `fittest`: 25 checks under ASan and UBSan -- sizes, identity through a
  padded stride, 3x blocks, reads inside the source in both directions,
  nothing written outside cw x ch.
- **7010** The image section: feckless_abi's `sections/image.txt` and the
  component `feckless_abi_image` -- the decoder half of
  `driver/jpeg_decode.h`, five names under `feckless_abi_image_v1`
  (`jpeg_new_decoder_engine`, `jpeg_del_decoder_engine`,
  `jpeg_decoder_get_info`, `jpeg_alloc_decoder_mem`,
  `jpeg_decoder_process`), the ones 7008's `image_esp.c` calls. Only the
  hardware is the host's: the engine is a driver singleton (a second
  `jpeg_new_decoder_engine()` fails) with DMA descriptors and an
  interrupt. stb_image, pngle, J40 and the rest of
  `feckless_image_handler` are plain code and link into the app's ELF;
  TJpgDec likewise, by adding `espressif__esp_jpeg` to `ELF_COMPONENTS`.
  The task and heap names `image_esp.c` calls were in the core list
  already (`xTaskCreateStaticPinnedToCore`, `ulTaskGenericNotifyTake`,
  `xTaskGenericNotify`, `heap_caps_*`, and the rest); `feckless_abi_run()`
  registers the table through a new weak reference, as for every section.
  An app that links `img_esp_ops()` calls `feckless_abi_require_image()`.
  The encoder half is left out until something uses it. The table was
  generated and compiled on a host; the names are IDF 5.4's, and the
  build of a launcher that links the component is the check that each is
  a real linker symbol.

## The 8000 series, toward v0.8.0

- **8001** Opens the 8000s. v0.7.0 is tagged with 7001-7010 in it (the
  nvs migration table, `esp_ota_set_boot_partition` and four more names
  in the core list, `feckless_image_handler` from the pure helpers to
  `img_decode()`, its ESP backends and `img_fit_draw()`, and the image
  ABI section). CLAUDE.md names the 8000s as the series in use. Next in
  this repository is whatever Defeatist's move to an ELF finds missing:
  the audio codec (`esp_audio_simple_dec_*`) and TLS are still decisions
  (a section each, or linked into the ELF), and the board is yet to run
  the image path. No code changed.
- **8002** feckless_image_handler: `vendor/` is on the component's public
  include path, so `#include "miniz.h"` works for an app that names the
  component. Defeatist's `i18n.c` inflates its tables with tinfl (the
  ROM's; only the declarations are needed) and took `miniz.h` from its
  `pngle` component, which goes when Defeatist adopts this component
  (its 8069); a second copy of pngle's miniz beside this one would have
  defined the same symbols twice. `stb_image.h`, `j40.h` and `pngle.h`
  come with it, which nothing is bothered by. Built: nothing to build on
  a host; the include path is the one `PRIV_INCLUDE_DIRS` had, moved.
- **8003** The crypto section: `feckless_abi`'s `sections/crypto.txt` and the
  component `feckless_abi_crypto`, `feckless_abi_crypto_v1`. Defeatist's
  move to an ELF (its 8070) found three things the ABI lacks; this is the
  one that is Mbed TLS: certgen.c (a self-signed P-256 certificate:
  the key, the X.509 writer, PEM), wifijoin.c (PBKDF2-HMAC-SHA1 for a
  Wi-Fi passphrase) and approve.c (a SHA-256). The launcher has Mbed TLS
  already, for its HTTPS and HTTP; linking a second copy into the app
  would be code twice for names the launcher can give.
  The list is what those three files call, and no more: the pk layer,
  `mbedtls_x509write_crt_*` and `mbedtls_x509_crt_*` on both majors;
  `mbedtls_pk_setup`, `mbedtls_pk_info_from_type`, `mbedtls_ecp_gen_key`,
  `mbedtls_sha256` and `mbedtls_pkcs5_pbkdf2_hmac_ext` on Mbed TLS 3.6
  (IDF 5.x); `mbedtls_pk_copy_from_psa` and the `psa_*` functions for a
  key, a hash and a key derivation on 4.0 (IDF 6.x), plus
  `psa_crypto_init`, which may be called again. The static inline functions in Mbed TLS's headers
  (`mbedtls_pk_ec()`, `psa_set_key_type()` and the other `psa_set_key_*`)
  have no symbol; `mbedtls_pk_ec()` calls `mbedtls_pk_get_type()`, which
  is in the list.
  *Two majors.* IDF 5.5 ships Mbed TLS 3.6 and 6.1 ships 4.0, and the
  names an app takes differ (Defeatist's files branch on
  `MBEDTLS_VERSION_MAJOR`, as its 6031 did), as do the structures they
  take. So a section can now hold names for one value of a key only:
  `@when mbedtls 3` ... `@end` in the file, `feckless_abi_filter_section()`
  in `cmake/abitable.cmake` for the launcher's table (its own major's names
  only, read from the Mbed TLS header, IDF's version if there is none), and
  the build check unchanged, since it reads the file whole. Each major has
  a marker symbol, `feckless_abi_crypto_mbedtls3` or `..._mbedtls4`,
  defined by a launcher of that major only; `feckless_abi_require_crypto()`
  refers to it and to `feckless_abi_crypto_v1`, so an app built for 3 on a
  launcher with 4 fails in `esp_elf_relocate()` naming the marker, not
  later with a `mbedtls_pk_context` of the wrong size. The component fails
  the build on Mbed TLS 4 without `CONFIG_MBEDTLS_X509_CREATE_C` (Defeatist's
  `sdkconfig.defaults.idf6` says IDF 6 puts the X.509 writer behind it).
  `feckless_abi.c` registers the new table through a weak reference, as for
  every section.
  *Checked:* each of the 27 Mbed TLS names for 3.6 and 33 for 4.0 (each
  list also holds its marker) against the real sources (Mbed TLS 3.6.3, and 4.0.0 with TF-PSA-Crypto at its submodule's
  commit): every one is declared in a header and defined in a `.c`, none is
  `static inline`. The five names the 3.6 side takes that 4.0 keeps in
  private headers (`mbedtls_pk_setup`, `mbedtls_pk_info_from_type`,
  `mbedtls_ecp_gen_key`, `mbedtls_sha256`, `mbedtls_pkcs5_pbkdf2_hmac_ext`)
  are in 4.0's sources too but are left out of its list, because Defeatist
  uses PSA there. `test/filter_test.cmake` (host, 19 checks): the filter's
  groups and `@end`, comments with brackets and semicolons, each major's
  marker and only its own, the names for 3 only and 4 only, no duplicate;
  it fails when a name is moved to the wrong group. `feckless_abi_crypto.c`
  and the header compiled at `-O2 -Wall -Wextra -Werror` against both
  Mbed TLS versions' headers: the launcher defines `_v1` and its major's
  marker, an app refers to `_v1` and its own.
  *Not built, no ESP-IDF in the session:* that a launcher links the table
  (every name a real linker symbol in IDF's own Mbed TLS build, with IDF's
  `sdkconfig`: IDF's Mbed TLS is a fork with ESP ports for SHA and the
  rest, so a name that is in upstream's sources can still be configured
  out), which is the first thing a launcher's build says; and not run on a
  Tab5. Avoidant has to link `feckless_abi_crypto` and move to this tag
  to give the section; Defeatist then calls `feckless_abi_require_crypto()`.
- **8004** The device's HTTPS identity is the launcher's: `feckless_https.h`,
  `feckless_cert.h` and `feckless_redirect.h` in `feckless_network_handler`,
  and four names in the ABI's network section. Defeatist's remote made its
  own certificate (certgen.c, devcert.c, 5121) and handed it to
  `httpd_ssl_start()`; with apps loaded by a launcher, and sandboxing
  planned, the key belongs to the launcher or, in an app's standalone .bin,
  its shim, which link this component either way. One certificate for the
  device, so one browser exception covers every app on it and survives
  firmware updates; and an app that is never given the key cannot leak it
  (today an ELF shares the launcher's address space and could read it: the
  boundary is the point of the design, not yet a wall).
  *`feckless_cert`*: certgen.c moved with its name changed and two changes:
  `O=Feckless`, and on Mbed TLS 4 `psa_crypto_init()` before the PSA key
  (it is idempotent, and without it `psa_generate_key()` is
  `PSA_ERROR_BAD_STATE`; Defeatist relied on the TLS stack having called
  it). Built without the X.509 writer (IDF 6 without
  `CONFIG_MBEDTLS_X509_CREATE_C`) it is two stubs returning
  `FECKLESS_CERT_ERR_NO_WRITER`, so a project that only includes the header
  or builds the component without starting a server is not asked to enable
  the writer; a launcher that tries to start one is told by log line and
  `ESP_ERR_NOT_SUPPORTED`. Hostname only in the certificate, as it was
  (`DNS:<name>.local`, no IP), so its fingerprint survives DHCP.
  *`feckless_https`*: `feckless_https_start(&h, &httpd_config, port)` is
  `httpd_ssl_start()` with the launcher's identity: the app's
  `httpd_config_t` is copied (handlers' `open_fn` included, which runs on
  the server task as for `httpd_start()`), the port is the argument. The
  identity is made at the first start (`feckless-` and the chip MAC's last
  three bytes unless the launcher called `feckless_https_set_name()` first,
  which is not in the ABI), kept in NVS namespace `feckless_https` with the
  key and certificate in one commit, loaded from there afterwards.
  `feckless_https_stop()`, and `feckless_https_fingerprint()` for the
  screen that shows it. Plain NVS, not `feckless_nvs_handler`: that would
  put another component into every app's manifest. One lock, created on
  first use.
  *Redirect*: `feckless_https_redirect` is a handler for the app's own
  port-80 server, which the app keeps (it steps aside for a setup portal;
  its `open_fn` refuses what is off the network). A request that reached
  port 80 by IP address (dotted IPv4, a bracketed IPv6 literal, no Host
  header, or a Host that is not a plain name) goes to `https://<name>.local`;
  one that came by a name keeps it; the HTTPS port is added when it is not
  443; the path is kept or becomes `/` (never cut). The status is 307, not
  Defeatist's 301: a 301 is kept by a browser for good, and this one
  depends on a name that must resolve. The decision is `feckless_redirect.c`,
  pure.
  **The name has to resolve, and nothing here makes it.** Defeatist serves no
  mDNS (no `mdns`, no hostname in the tree), so `feckless-xxxxxx.local`
  resolves only where the network's own DNS knows it. A redirect to a name
  that does not resolve is worse than leaving the IP alone. The launcher
  needs an mDNS responder for the name `feckless_https_set_name()` /
  the default gives (IDF's `mdns`, a registry component, so a manifest
  change and a new `dependencies.lock`): the next patch, or this redirect
  is not to be turned on. Also: Android's browsers do not all resolve
  `.local`.
  *ABI*: `feckless_https_start`, `_stop`, `_fingerprint` and `_redirect`
  under `feckless_abi_network_v1` (adding names is compatible);
  `httpd_ssl_start()` and `httpd_ssl_stop()` are deliberately not
  exported. `feckless_abi_network.h` includes `feckless_https.h`. The
  network section's CMake warns without `CONFIG_ESP_HTTPS_SERVER_ENABLE`
  (a launcher fails to link; an app's own build is not affected, so it is
  not an error). `feckless_network_handler` gains `esp_http_server` and
  `esp_https_server` in its REQUIRES, both IDF's.
  *Checked.* On a host against the real Mbed TLS 3.6.3 and 4.0.0
  (built from source): `test/certtest.c`, 26 checks per version, and
  `test/certcheck.sh`, which has OpenSSL read what was made -- subject,
  issuer, lower-case SAN with no IP, CA:FALSE, digitalSignature,
  ecdsa-with-SHA256, P-256, v3, validity 2026-01-01 to 2049-12-31,
  self-verification, key and certificate a pair, fingerprint equal to
  OpenSSL's, a 16-byte positive serial. `test/certnowriter.c` builds the
  file with the writer undefined and links it with no Mbed TLS.
  `test/redirecttest.c`, 40 checks under ASan and UBSan: address to name,
  name kept, header injection and host-looking junk refused, the path kept
  or "/", 63-character names, a path too long, exact-fit buffers. The
  glue (`feckless_https.c`) compiled at `-O2 -Wall -Wextra -Werror` against
  stub IDF headers and both Mbed TLS versions' real ones; that found a
  `/*` inside a comment, now fixed. `make -C test` (wifistore 10088,
  netlink 46, redirect 40) passes; the cert tests need a built Mbed TLS of
  each major (`make run-cert MBED36=... MBED40=...`) and are not in CI.
  *Not checked:* any of it linked or run on a Tab5 -- no ESP-IDF in the
  session. That `esp_https_server`'s `httpd_ssl_config_t` and the
  `HTTPD_SSL_CONFIG_DEFAULT()` it fills are as the stub assumed (the
  fields are the ones Defeatist's remote.c set); that `port_secure` is
  what `httpd_ssl_start()` binds; NVS's string size limit for the key and
  the certificate; the time it takes to make the key on the P4.
  Defeatist follows: `remote.c` calls `feckless_https_start()` and its
  redirect handler, and `certgen.c`, `devcert.c` and the PBKDF2 in
  `wifijoin.c` (which `wifi_psk()` already is) go; then the crypto section
  of 8003 shrinks to the one SHA-256 `approve.c` takes.
- **8005** The name 8004's redirect sends a browser to now resolves:
  `feckless_https_start()` starts an mDNS responder for it. 8004 said the
  redirect to `<name>.local` is worse than useless without one; nothing in
  Defeatist, Avoidant or this repository answered mDNS. On the first
  successful start: `mdns_init()` (which returns OK when already up),
  `mdns_hostname_set(name)`, `mdns_instance_name_set(name)` and an
  `_https._tcp` service on the port. The interface is the one the IDF's
  `mdns` predefines for the Wi-Fi station (`WIFI_STA_DEF`, which wifi.c
  makes; `CONFIG_MDNS_PREDEF_NETIF_STA` is on by default, and so is the AP
  one, which a setup portal gets). **USB Ethernet is not covered**: its
  netifs have their own keys (ethernet.c's `attach()`), not `ETH_DEF`, and
  registering them with `mdns_register_netif()` and driving them from the IP
  events is a patch of its own, not guessed at here; over the cable the name
  resolves only where the network's DNS knows it. A failure to start is a
  log line and not fatal.
  *The name is part of the identity.* It is stored with the key and
  certificate in the same commit (`name`), and a load takes it from there, so
  the mDNS hostname, the certificate's SAN and the redirect's target cannot
  differ even if `feckless_https_set_name()` is later given another. That
  function now makes its argument a DNS label (`feckless_dns_label()`: lower
  case, anything else '-', no run or edge of them, 63 characters; pure, 14
  new checks in `redirecttest`, 54 in all under ASan and UBSan), and ignores
  one that leaves nothing. The default name moved into one function used by
  both the identity and the redirect.
  *Manifest:* `feckless_network_handler/idf_component.yml` gains
  `espressif/mdns: ">=1.8.0"`, from the registry, which a session cannot
  reach; a range and not a pin, on the reasoning the manifest already gives
  for `esp_wifi_remote` (a pin the registry cannot satisfy stops the project
  configuring). So **every project that names this component re-resolves its
  lock on its next build**, and the diff wants reading. I read the API from
  esp-protocols' `mdns-v1.14.1`: the four functions' signatures match the
  stub the glue was compiled against, `mdns_init()` returns OK when already
  initialised, and the component needs IDF >= 5.0.
  *Checked:* the glue recompiled at `-O2 -Wall -Wextra -Werror` against stub
  IDF headers and both Mbed TLS versions; the handler's host tests pass
  (wifistore 10088, netlink 46, redirect 54). *Not checked:* that it links,
  or answers a query on a Tab5 (`avahi-resolve -n feckless-xxxxxx.local`, or
  `ping`, from another machine is the test; the log line is `answering mDNS
  as ...`), that mDNS and the esp_hosted radio's multicast filtering agree
  (the C6 firmware may drop 224.0.0.251: the first thing to look at if the
  line is there and nothing resolves), the memory the responder takes.
- **8006** The network section no longer lists `httpd_resp_send_404`, which
  stopped Avoidant linking on IDF 6.1 (`undefined reference to
  'httpd_resp_send_404'` from `g_feckless_abi_network_elfsyms`). In
  `esp_http_server.h` it is a `static inline` wrapper over
  `httpd_resp_send_err(r, HTTPD_404_NOT_FOUND, NULL)`, so there is no linker
  symbol for the table to point at. I read the header of both `v5.5.5`
  (line 1366) and `release/v6.1` (line ~1457): it is inline in both, so this
  was not a 6.1 change. 7003 added the name from a scan of Defeatist's
  source and said none of its names was an inline; that was wrong for this
  one. A launcher that linked the network section with this name could not
  have linked, so none I know of exports it (I have not checked how
  Avoidant built the section before 0046), and removing it is not an ABI
  break: the section's version stands. An app that
  calls it compiles the body into itself and calls `httpd_resp_send_err`,
  which stays exported, so nothing that loads depends on the name; none of
  the apps' sources import it. No weak stand-in was added (as was done for
  `__issignalingf`): there is nothing to be compatible with.
  *Not checked:* the other names in this section and the core list. I
  scanned them against sparse copies of the IDF headers; the scan cannot
  tell an inline wrapper from a real function with an inline neighbour, and
  the sparse trees have no lwip, so the `lwip_*` socket calls and
  `ipaddr_addr` (real functions in lwip's `sockets.c` and `ip4_addr.c`, from
  memory) are unverified. If the next link names another symbol, the fix is
  the same one line. Not built with ESP-IDF, not on a Tab5.
- **8007** The crypto section shrinks to hashing, as 8004 said it would
  once the device's certificate was the launcher's. `sections/crypto.txt`
  now lists `mbedtls_sha256` (Mbed TLS 3.6) and `psa_crypto_init` and
  `psa_hash_compute` (4.0), with each major's marker symbol: two names for 3.6 and three for 4.0, where
  8003 had 28 and 34 (counted through the section filter).
  Gone: the pk layer, the X.509 writer, key generation and PBKDF2. Keys and
  certificates are `feckless_https_*`'s, in the network section, and an app
  is never given one; a Wi-Fi PSK is `wifi_psk()`. The one app that made its
  own certificate, Defeatist, stopped in its 8073, and `approve.c`'s
  SHA-256 is what is left of its Mbed TLS use.
  **It is a new section version, 2:** `feckless_abi_crypto_v1` is now
  `_v2` (`FECKLESS_ABI_CRYPTO_VERSION`, the section file's `@symbol`, the
  table's name and the component's CMake), as the rule for removing a name
  asks. Nothing needs both: I looked for `feckless_abi_require_crypto` and
  `feckless_abi_crypto` in Avoidant's and Defeatist's sources and manifests
  and neither names it, so no launcher or app built so far required v1; the
  other apps' sources I did not look in. Also gone: the component's check for
  `CONFIG_MBEDTLS_X509_CREATE_C` on Mbed TLS 4 (the section no longer
  exports the writer; `feckless_cert.c` still needs it, and Avoidant's
  `sdkconfig.defaults.idf6` sets it), and the header's and READMEs' words about
  keys and X.509.
  Checked: `cmake -P components/feckless_abi/test/filter_test.cmake` passes,
  edited for the new list (each major has its marker and its own hash name,
  and nine names that version 1 had are in neither). Not built with
  ESP-IDF; the table is generated by the same two cmake calls as before and
  I have not seen it generated. **A launcher that links the section re-links
  with a table of two or three names**, nothing else to do.
- **8008** The audio section: feckless_abi's `sections/audio.txt` and the
  component `feckless_abi_audio`, `feckless_abi_audio_v1`. Defeatist's
  first ELF link (its 8090) left esp_audio_codec's names undefined, and
  linking the codec into the ELF cannot work: its decoders are
  precompiled archives built without `-fPIC` (absolute `R_RISCV_HI20` /
  `LO12` relocations, no PC-relative or GOT ones), and a `-shared` link
  of 2.5.0's esp32p4 libraries with Espressif's esp-14.2.0 toolchain and
  `project_elf()`'s flags stops with 76 "can not be used when making a
  shared object; recompile with -fPIC". Only Espressif can rebuild them,
  so the launcher links the codec and the app takes it from here.
  The list is the decoder half of the public API, 18 names:
  `esp_audio_simple_dec_*` and `esp_audio_simple_check_audio_type` (what
  Defeatist's decoder.c and netdec.c call: open, process, get_info,
  close), the one-type `esp_audio_dec_*`, both `register_default()`s and
  `unregister_default()`s, and `esp_audio_codec_get_version`. None is an
  inline. Left out until something uses them: the encoder, and `_reg.h`'s
  registration of an app's own decoder or parser, which would leave the
  launcher's codec holding function pointers into an ELF that has gone.
  *The pin is part of the section.* The app compiles the structures it
  hands the codec (`esp_audio_simple_dec_cfg_t`, each decoder's cfg, the
  info and frame structs) from its own copy of the headers, and the
  launcher's codec reads them. So the component's manifest pins
  `espressif/esp_audio_codec: "2.5.0"` exactly, and an app and a
  launcher at the same tag build against the same one. 2.5.0 because
  2.6 needs P4 silicon revision 3.0 and the Tab5s so far are v1.3; it is
  what Defeatist's lock has held. Moving the pin to a version whose
  structures differ is `audio_v2`. Which decoders `register_default()`
  registers is the launcher's Kconfig (`CONFIG_AUDIO_DECODER_*_SUPPORT`,
  all on by default); the headers read no Kconfig.
  `feckless_abi.c` registers the table through a new weak reference, as
  for every section. An app names `feckless_abi_audio`, calls
  `feckless_abi_require_audio()`, and leaves esp_audio_codec out of its
  `ELF_COMPONENTS`.
  *Manifest:* a registry dependency, so a project that names this
  component re-resolves its lock, and the diff wants reading. The
  registry was not reachable from the session; the 2.5.0 sources came
  from esp-adf-libs at a791bb9 ("Update esp_audio_codec to v2.5.0").
  *Checked* with Espressif's riscv32-esp-elf esp-14.2.0, no ESP-IDF:
  the table generated by `feckless_abi_write_table()` and compiled with
  `feckless_abi_audio.c` at `-O2 -Wall -Wextra -Werror` against
  elf_loader's `private/elf_symbol.h`. Each of the 18 names is a defined
  global in 2.5.0's esp32p4 archives or the component's own `src/`. A
  static link of the table, the component's three `src/*.c` (all decoders
  on) and the two archives leaves no `esp_audio_*` or `esp_*_dec_*`
  reference undefined; what is left is libc, libm, libgcc,
  `esp_log_timestamp`, `esp_chip_info` and `operator new`/`delete`, which
  a launcher has. An app shaped like Defeatist's calls, linked as
  `project_elf()` does, passes `abicheck.cmake` with the real lists:
  "8 symbols, all in feckless_abi_v1 + feckless_abi_audio_v1"; without
  `feckless_abi_require_audio()` it fails naming the section; without
  `audio.txt` it fails on the same names as Defeatist's 8090 build.
  `feckless_abi.c` compiles at `-O2 -Wall -Wextra -Werror` before and
  after, against elf_loader's headers and IDF stubs. `filter_test`
  passes. *Not checked:* a launcher built with ESP-IDF that links the
  section (the component manager resolving the pin, the codec's
  `add_prebuilt_library()` archives reaching the launcher's link through
  `WHOLE_ARCHIVE`), and nothing on a Tab5. Avoidant links
  `feckless_abi_audio` to give the section. Defeatist then names it,
  calls `feckless_abi_require_audio()`, and drops esp_audio_codec from
  `ELF_COMPONENTS` and 8090's link-line loop.
- **8009** `abort` in the core list. Defeatist set
  `CONFIG_COMPILER_OPTIMIZATION_ASSERTIONS_SILENT` (its 8095, for the
  .bin's 3 MB slot), and its ELF's next clean build failed the ABI check on
  one name: `abort`. With assertions silent, IDF's `esp_err.h` makes
  `ESP_ERROR_CHECK()` call `abort()` where it called
  `_esp_error_check_failed()` (exported); the silent `assert()` still calls
  `__assert_func`, with NULLs, which is exported already. `abort` is a real
  function on both majors (`esp_libc/src/abort.c` in release/v6.1,
  `newlib/src/abort.c` in v5.5.1), so the launcher's table can point at it.
  Adding a name is compatible: the ABI's version stands.
  *Checked* with Espressif's esp-14.2.0 toolchain: the core table generated
  by `feckless_abi_write_table()` compiles at `-O2 -Wall -Wextra -Werror`
  with `extern int abort;` (the existing pragma covers the builtin's
  mismatch, as for `memcpy`) and refers to `abort`. An app ELF whose
  `app_main()` is a silent `ESP_ERROR_CHECK()`, linked as `project_elf()`
  does, passes `abicheck.cmake` with this list and fails naming `abort`
  without it. `filter_test` passes. Not built with ESP-IDF, not on a Tab5.
  A launcher re-links with one more entry; an app built with silent
  assertions needs a launcher at this tag or later.
- **8010** `feckless_keyboard`: Spurious's on-screen keyboard, lifted. The
  StarDict reader (spurious-stardict-reader-for-m5tab5, main.c at daa69a6)
  has the only on-screen keyboard among the Tab5 projects: three rows of
  ten -- q to p; a to l and an apostrophe; z to m, `-`, `.` and del --
  lower case, each key a rectangle with its label centred. Defeatist has
  none (its `portal.h`: one written for a passphrase typed once per network
  would be the largest thing on the screen), and ESP-IDF's only keyboard
  is LVGL's, which brings its own display stack beside gfx. Avoidant's
  Wi-Fi page and Defeatist's search want one; this is the first step, the
  code as it is, so the next ones (shift, digits and symbols, landscape,
  masking, redrawing only what changed) are changes to one component
  rather than to each app's copy.
  The API: a `kbd_t` saying where the band is (`x`, `y`, `w`), each row's
  height, the label scale and two colours; `kbd_draw()` puts every key in
  the framebuffer and the caller blits; `kbd_hit()` gives the character
  under a tap, `KBD_DEL`, or `KBD_NONE` outside the band; `kbd_edit()`
  applies one to a string as Spurious did (del drops the last character, a
  character is appended while one more fits). It owns no task and no touch:
  the app's UI code draws it and hands it taps, so whatever writes the
  screen stays the one thing that does (Defeatist's `ui_task`). Spurious's
  fourth row -- Up, Down, space, sounds, clear -- stays Spurious's.
  Plain code, so it links into an app's ELF (`ELF_COMPONENTS`), as
  `feckless_image_handler`'s decoders do; it calls `gfx_fill_rect`,
  `gfx_draw_text`, `gfx_text_w`, `strcmp` and `strlen`, all in the core
  list. No ABI change. It REQUIRES `feckless_graphics_handler` (for
  `gfx.h`) and nothing else; the gfx calls it makes are the same at v0.5.0,
  the tag Spurious is on, as now.
  *Checked:* `test/kbdtest` runs it against a copy of Spurious's own
  table, `key()`, `draw_keyboard()`'s three rows and `search()`'s keyboard
  branch, with the real `gfx.h` and the gfx calls recorded: the same 60
  calls in the same order with the same arguments, and the same text after
  a tap on each of the 720 x 264 pixels of the band on an empty, a short
  and a full query (570,240 taps); plus a band moved and 725 wide (its five
  leftover pixels are the tenth column's, as Spurious's were), taps outside
  it, and the edit at its limits. ASan and UBSan; two deliberate breaks
  (the last column, a label one pixel over) each fail it. The source
  compiles with Espressif's esp-14.2.0 at `-O2 -Wall -Werror=all -Wextra
  -Werror=extra -fPIC`, 768 bytes. CI runs the test. Not built with
  ESP-IDF; Spurious using it is its own patch, after a tag.
- **8011** `feckless_keyboard` becomes a keyboard: four rows, staggered as
  an ANSI one is, a number row, shift, and a symbol page. 8010 was
  Spurious's three rows of ten, lower case, as they were; with it in one
  place, this is the change Avoidant's Wi-Fi page and Defeatist's search
  were waiting for.
  *The layout,* in quarters of a key, eleven keys across (`KBD_UNITS`), so
  65 px keys on a 720 px portrait screen and 116 in landscape:
  `1`-`0` and `-` from the left edge; `q`-`p` half a key in; `a`-`l` and
  `'` a quarter further; `z`-`m`, `,` and `.` half a key further again --
  the offsets of a real keyboard. The stagger's spaces on the left hold
  `#+` (before `a`) and `shift` (before `z`), and `del` follows `.`; the
  rows' other ends are left empty. Each key is a span in quarters
  (`kkey_t` tables, one per row), and drawing and hit-testing both place it
  with one function, `key_x()`, so they cannot disagree.
  *shift* is a phone's: once for the next key (the number row's
  `!@#$%^&*()_`, capitals, `" < >`), used up by the character it types but
  not by `del` or `#+`; twice to lock, which is capitals only, as caps lock
  is, and is labelled `SHIFT`; a third time off. *`#+`* (`ab` while on)
  turns the three letter rows into the symbols shift does not give:
  ``= + [ ] { } \ | ; :``, `` ` ~ / ? @ # $ % & ``, `! * ( ) _ < >`; the
  number row stays digits and a shift waits for the letters. With the two,
  every printable ASCII character but space has a key; space, enter and
  the like are the app's, as Spurious's row under the keyboard is. A lit
  modifier is drawn in the new `on` colour. The font has no arrows or
  keycap symbols (Ark12's subset has none of U+2190-21FF or U+2300-23FF),
  so the modifiers are words a scale smaller than the characters.
  **The API changes, so an app changes with it** when it moves to this
  tag: `KBD_ROWS` 4 and `kbd_h()` with it; `kbd_t` gains `on` and the state
  (`shift`, `symbols`, zero to start); `kbd_hit()` takes the `kbd_t`
  mutable and returns `KBD_STATE` for shift or `#+` -- redraw after
  anything but `KBD_NONE`; `kbd_edit()` ignores `KBD_STATE`. Spurious, at
  v0.8.5, keeps 8010's until its next patch; its `static const kbd_t` will
  not compile against this one.
  *Checked:* `test/kbdtest`, rewritten: each row's first key where ANSI
  puts it, at 720, 725 and 1280 px wide (and the q/a/z offsets as a half,
  a quarter and a half key, to a pixel); no key past the band or over
  another; every pixel of the band in all four states taps the key drawn
  over it, or nothing in the stagger's gaps (1,013,760 taps); shift's
  states, what uses up a shift and what does not, lock as capitals only,
  the symbol page and back; a key for each of the 94 printable characters;
  taps off the band; `kbd_edit()`. ASan and UBSan; three deliberate breaks
  (a shift never used up, `a` a quarter out, taps a pixel off the drawing)
  each fail it. `make preview` (new, `render.c`) draws the four states with
  the real gfx.c and Ark12 into PPMs, and they were looked at. The source
  compiles with Espressif's esp-14.2.0 at `-O2 -Wall -Werror=all -Wextra
  -Werror=extra -fPIC`, 1,218 bytes, calling only `gfx_fill_rect`,
  `gfx_draw_text`, `gfx_text_w` and `strlen`. Not built with ESP-IDF.
- **8012** `feckless_libversions`: the library and licence list, made one
  copy, as 8010 made the keyboard one. Avoidant's 0028
  `cmake/libversions.cmake` (Lothesome's, Mahjong's and Defeatist's
  before it) becomes `cmake/libversions.cmake` here, called through
  `feckless_libversions(<target> NAME <app> LICENSE <spdx>)` from
  `project_include.cmake`. What it reads is as it was -- the lock, the
  project's vendored `components/`, Ark Pixel's commit from
  `gen_ark12.py`, the app's git commit -- with three changes: a
  component's directory is the build's own when it is one of the build's
  components (so `IDF_COMPONENT_MANAGER=0` and an ELF build of fewer
  components find their licences), else `managed_components/` beside the
  lock; Galmuri and Arabixel Basic are listed beside Ark Pixel, since
  their licences travel with the firmware too; and the table is
  `libv_t { module, checkout, licence }`, not `char *[3]`.
  `libv_draw()` draws Avoidant's settings page's three columns into a
  band (module, checkout, licence at 0, 45% and 70%), as many rows as
  fit and "and N more" when they do not, returning how many it drew so
  an app can page. No snprintf; calls only `gfx_draw_text`.
  **An app changes with it** when it moves to this tag: its own
  `cmake/libversions.cmake` goes, `k_libversions[i][0]` becomes
  `.module`, and its loop becomes `libv_draw()`; Spurious, which has no
  list yet, gets one with the call in `elf/CMakeLists.txt` and the
  component in `ELF_COMPONENTS`.
  *Checked:* `test/libvtest` -- rows, column positions and cut widths,
  colours, "and N more" (and 12,344 more), paging through to the end,
  zero-row and out-of-range bands -- against recorded gfx calls, ASan and
  UBSan; `make gen` runs the generator in script mode on a fixture lock
  and vendored component and checks every row, cmake_utilities left out,
  and the header compiling at `-Wall -Wextra -Werror`. Run in script mode
  on Avoidant's lock: 43 entries. Not built with ESP-IDF.
- **8013** `feckless_libversions` is data only. Compared against the
  other four apps' copies before the tag: every one draws the list its
  own way (columns sized to the text, two lines in portrait, paging,
  Lothesome's landscape text, Defeatist's one string a row), so
  `libv_draw()` and the component's source go, and with them the
  dependency on `feckless_graphics_handler`; the header is all that is
  left, and the generated one defines `libv_t` itself, so code including
  it needs no REQUIRES. Alongside `libversions.h`, `libversions.tsv`:
  the same rows tab-separated under a header line, for documentation
  (standards.md asks for the list there too) or a release, at
  `LIBVERSIONS_TSV`. From the copies: `EXTRA "module|checkout|licence"`
  rows, last and in order, for what only the app knows (Mahjong's
  README-pinned vendored files, Noto glyphs and MurmurHash2; Errant's
  BMI270 blob, world tile and cJSON on IDF 5); `NO_IDF`, as Defeatist
  leaves ESP-IDF out; pngle, stb_image and J40 at
  `feckless_image_handler`'s pins, for any build that has it (Defeatist's
  8069 rows, now everyone's); esp_jpeg's licence with "+ TJpgDec (ChaN)";
  CC0-1.0 recognised. A `\` or `"` in a row is escaped in the header.
  *Checked:* `make -C components/feckless_libversions/test` runs the
  generator in script mode on the fixture -- now with esp_jpeg and the
  image handler -- with three EXTRA rows (one with quotes, one bare) and
  with NO_IDF, checks every row of both files and the EXTRA order, and
  compiles a file including the header and the public one together at
  `-Wall -Wextra -Werror`. Not built with ESP-IDF.
- **8014** `feckless_libversions` reads esp_ipa's licence as Espressif
  MIT: its file opens "ESPRESSIF MIT License", which matched neither
  "Espressif Modified MIT" nor anything but the plain "MIT License" test.
  Found moving Unprofitable Mahjong to it, whose vendored esp_ipa the
  component's scan of `components/` now lists. *Checked:* the fixture
  gains a vendored component with esp_ipa's licence file and manifest;
  `make -C components/feckless_libversions/test`, both runs.
- **8015** Ark12 draws IPA. Spurious's pronunciations came out as boxes:
  Ark has no glyph at 12px, in any cut, for IPA Extensions, the stress
  and length marks or the superscripts, and Galmuri's, which it has, are
  a larger font (7 px wide on an 8-row x-height against Ark's 5 on 6).
  `RANGES` gains Latin Extended-B and Greek (β θ χ), both in Ark's
  monospaced cut; `tools/ipa12.py` draws the other 88 for Ark's 6×12
  cell -- turned and mirrored Ark letters where IPA defines them so (ə is
  e turned, ɔ is c mirrored), Ark's own glyph where IPA's is the same
  shape (ɡ ǀ ǃ ʼ), and bitmaps in Ark's metrics for the rest -- added by
  `add_ipa()` on every path, which stops if Ark already draws one.
  32,334 glyphs, 302 more; 385,513 bytes, 2,933 more. Combining marks
  (the tie bar, the nasal tilde) are not drawn: gfx has no zero-advance
  mark yet.
  *Checked:* the generator first reproduced the committed `ark12.c` and
  `ark12.h` byte for byte from Ark at ARK_COMMIT and Galmuri 2.40.3;
  regenerated, every one of the 32,032 glyphs before decodes to the same
  rows (`reencode()`, compared) and only the 302 are new. The graphics
  handler's texttest gains `test_ipa()` -- 96 IPA letters drawn
  halfwidth, ə is e turned and ɔ c mirrored pixel for pixel, ˈ above row
  4 and ˌ below row 9, həˈləʊ six cells -- and its golden count and hash
  move to the new table: 423,979 checks, no failures. The keyboard's test,
  which draws with the real font, passes. A sheet of transcriptions drawn
  from the new table was looked at. Not built with ESP-IDF.
- **8016** `feckless_mail`: the outgoing mail account, and a form to set
  it. Jinxed Writer's spec (section 6) mails notes out over SMTP and wants
  the host, port, login, app password and recipient kept "the same way the
  saved Wi-Fi networks are", and set from a settings page; set once in a
  launcher, an app it runs should find it, as the networks are found.
  `mailcfg.h`: a `mailcfg_t` (host, port -- 0 for 465 or 587 --, TLS or
  STARTTLS, login, password, From -- "" for the login --, To) as one
  versioned blob under `acct` in the `feckless_mail` namespace (or the
  caller's), through `feckless_nvs_handler`, so it links into an ELF and
  runs on the launcher's NVS (the nvs section). No encryption of its own,
  for wifistore.h's reasons. `mailcfg_check()` refuses control characters
  anywhere (a CR or LF would be a second SMTP line or header), a host
  without a dot, an empty login or password, and a From or To that is not
  one plain address, each with a sentence naming the field;
  `mailcfg_save()` stores nothing that fails it and zeroes the strings'
  tails. `mailcfg_domain()` gives `@example.com` for the writer's status
  line. Plain SMTP is not offered.
  `mailform.h`: the form, in feckless_keyboard's manner -- no task, no
  touch: a rectangle and a row height from the app, `mailform_draw()`,
  taps to `mailform_tap()` and a USB keyboard's characters, Tab, Enter and
  Escape to `mailform_key()`. A row a field, Security as two buttons, the
  password masked with Show, Cancel and Save, and with `osk` the on-screen
  keyboard and a space bar under them. Save runs the check and puts its
  sentence under the rows with the field it names focused. Sending is not
  here yet.
  *Checked:* `make -C components/feckless_mail/test` (CI runs it): the
  checks, the NVS round trip against a fake, and the form driven by keys
  and taps through the real gfx.c and feckless_keyboard at 720 x 1280 with
  the keyboard and 1280 x 720 without, every pixel of each band tapped
  (ASan, UBSan); both sources at `-O2 -Wall -Wextra -Werror`. Every call it
  makes is in the core list or the nvs section. Not built with ESP-IDF.

## The 9000 series, after v0.9.0

The 8000s ran on through the v0.8.x point releases and into v0.9.0, whose
one new thing was 8016. The 9000s start after that tag.

- **9001** `feckless_mail` sends: `mailsend()`, SMTP over TLS or STARTTLS.
  Jinxed Writer's settings page wants a test button for the account 8016
  keeps, and its spec (section 6) a background send. `mailsend.h`: one
  plain-text message, subject and body UTF-8, from `mailcfg_from()` to the
  account's To, within one `timeout_ms`; a `mailsend_result_t` with a code
  (config, memory, DNS, connect, TLS, auth, rejected, protocol, timeout),
  the last SMTP code, and a sentence that carries the server's own words
  and never the password. `mailsmtp.c` is the conversation alone over a
  transport of four calls: greeting, EHLO and its capabilities, STARTTLS
  when the account says so -- refused outright, password unsent, when the
  server does not offer it, and refused when the server sends anything
  before the handshake (RFC 3207 4.2) -- then AUTH PLAIN, or LOGIN where
  PLAIN is not offered, MAIL, RCPT, DATA with the body made CRLF and
  dot-stuffed and a non-ASCII subject as RFC 2047 encoded words cut on
  letter boundaries, a CR or LF in the subject refused before a byte is
  sent, and QUIT. `mailsend.c` is the transport: getaddrinfo, a connect
  bounded by select(), SO_RCVTIMEO/SO_SNDTIMEO set to what is left of the
  deadline before each call, and Mbed TLS over the same socket through
  set_bio (not esp-tls, which cannot upgrade a connection that has carried
  plain SMTP), verifying against `esp_crt_bundle` and the host name. On
  Mbed TLS 3.6 a CTR-DRBG is given to the config; on 4.0, which has no
  such call, `psa_crypto_init()` -- feckless_cert.c's split. Not in the
  ABI: an ELF app that calls it fails the check on the Mbed TLS names;
  one that does not never pulls the object in.
  *Checked:* `make -C components/feckless_mail/test` gains `smtptest`: a
  scripted server checking every line the client sends, each script run
  with replies whole and a byte at a time -- SMTPS with PLAIN, STARTTLS
  with LOGIN only (and an unanswered QUIT still a success), no STARTTLS
  offered with no AUTH on the wire, data before the handshake, a failed
  handshake, a refused login (multi-line 535 in the sentence, the password
  not), no usable login method, a refused recipient, a timeout, a drop, a
  greeting that is not SMTP, the subject's encoded words, RFC 4648's
  base64 vectors and the Date header (ASan, UBSan). `mailtest` still
  passes. mailsmtp.c at `-O2 -Wall -Wextra -Werror`; mailsend.c at
  `-O2 -Wall -Werror=all -Wextra -Werror=extra` against Mbed TLS v3.6.2's
  and v4.0.0's real headers with stubs for IDF's. Not built with ESP-IDF;
  not yet run against a real server.
- **9002** `mailsmtp.c`'s failure sentence without snprintf. Jinxed
  Writer's build stopped on `fail()`: `"%s: %.*s"` into the 128-byte
  `why`, a caller's sentence and up to 64 bytes of the server's line,
  which the RISC-V GCC's `-Werror=format-truncation` counts as up to 140.
  Host GCC said nothing at `-O2 -Wall -Wextra -Werror`, nor at
  `-Wformat-truncation=2`, which is how 9001 passed its check. Now
  strlcpy and strlcat, which cut where they must and have no format to
  warn about; the server's words get whatever room the caller's leave.
  *Checked:* `make -C components/feckless_mail/test` (smtptest's refused
  login still finds "Login refused: 535 5.7.8" in the sentence). Not
  built with ESP-IDF -- the failing build was the user's, and it is the
  one to rerun.
- **9003** `feckless_fetch`: one file downloaded to a volume, resumably,
  in `feckless_network_handler`. Defeatist's podcast downloader (its
  `poddl.c`, Defeatist 8020-8057, measured on the board there) less what
  was a podcast's, so that Jinxed Writer's dictionary download and any
  other can have what it learned. Its own ~220 s for 15 MB, one
  connection reopening and fsyncing the file every 64 KB, is what made
  the case: Defeatist's single connection measured three times that.
  `feckless_fetch.h`: redirects by hand (relative, scheme-relative, up to
  six; https only if asked), a part file renamed only when whole and the
  caller's VERIFY says yes, resume with Range and If-Range against the
  part file's `.id` (first reply's length and validator, a map of the
  bytes on the card, written to `.id.tmp` and renamed), up to three
  connections in 1 MB stripes for a file of 8 MB and up from a server
  with `Accept-Ranges: bytes`, one writer task leasing the card
  (`storage_io`, BACKGROUND) 16 KB at a time and gathering a segment
  64 KB at a time, a failed connection retried 1, 3 and 10 s later,
  pause, cancel, progress every 0.1 MB, play-while-downloading
  (`feckless_fetch_live`), and `feckless_fetch_why()` for a status
  line. What was Defeatist's alone -- the folder layout, the old part
  file's move, the extension, the pictures and their sidecar, the
  socket budget -- comes back to it through one callback: START,
  HEADERS (may rename), VERIFY (may refuse), DONE, CANCELLED, on the
  download's task with the card not leased. The code is poddl.c's, its
  comments carried with their numbers written "Defeatist 8043" so they
  are not read as this series'. Two changes from it: **a reply with no
  Content-Length** (chunked) read nothing -- a segment ending at -1 was
  "whole" before its first byte, and an empty file was renamed into
  place -- and now reads to the stream's end; and **a scheme-relative
  redirect** (`//host/path`) was taken for a path on the same host. Not
  ported: the thirds of Defeatist 8043 (stripes only, though a map in
  thirds still resumes) and the picture fetch. The network section
  gains the eight names, and says that the two structs are its now.
  `feckless_network_handler` requires `feckless_storage_handler` by
  name, so an app naming the one names the other. Helpers need
  `CONFIG_FREERTOS_TASK_CREATE_ALLOW_EXT_MEM`; without it, one
  connection. *Checked:* `make -C components/feckless_network_handler/test`,
  with the new `fetchtest`: the tasks on pthreads, an in-memory server
  with Range, If-Range, ETags and redirects, and a storage fake that
  fails the run if the lease is taken twice, held across a network
  read or left held. Twelve cases, every file compared byte for byte:
  one stream with its folders made and the events in order; three
  connections on 20 MB (21 requests, three at once, every byte served
  once); no Accept-Ranges; no Content-Length (which fails with
  poddl.c's line put back); four redirect cases; pause and resume on
  one and on three connections (8.3 of 12.6 MB served again, the
  first request a Range); a resume whose file changed, which starts
  over; a read broken mid-way, retried; 404, no connection, VERIFY
  refusing, starting while one runs; cancel running, cancel paused,
  discard; the name chosen at HEADERS. Under ASan and UBSan, and clean
  under ThreadSanitizer (`run-fetch-tsan`). `feckless_fetch.c` compiles
  against ESP-IDF v6.1's own `esp_http_client.h` and `esp_crt_bundle.h`
  at -O2 with `-Wall -Wextra -Werror`, and at `-Wformat-truncation=2`
  and `-Wformat-overflow=2` at -O2 and -Os, after the three copies into
  a caller's buffer became `copy_out()` (9002's lesson). Not built with
  ESP-IDF; not run on a board. Defeatist and Jinxed Writer change over
  to it in their own repositories.
- **9004** `feckless_fetch`'s statics in PSRAM, where the app allows it.
  They are 16,144 bytes of `.bss` -- the addresses, paths and header
  buffers, the writer's state, the helpers' -- and a component's
  zero-initialised statics are internal RAM unless something moves
  them, which on a Tab5 is the radio's DMA pool. In Defeatist they are
  the launcher's (the `.bin` runs the code and exports it; its player
  ELF is in PSRAM already), and Defeatist once lost its radio to 12 KB
  of `.bss` (its 5178). So every static over a few bytes carries
  `EXT_RAM_BSS_ATTR`: IDF's `.ext_ram.bss` with
  `CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY`, nothing without it, so an
  app that has not set the option is as before. None is a FreeRTOS object
  (the queues, the mutex and the helpers' TCBs are on the heap), and none
  is touched with the cache off. The network handler's README asks for
  the option. *Checked:* with the option off, `.bss` is 16,144 bytes as
  before; on, 160 stay and 15,872 go to `.ext_ram.bss` (15,736 against
  ESP-IDF v6.1's own `esp_attr.h`, whose `__COUNTER__` names a section
  for each). `make -C components/feckless_network_handler/test` passes,
  `fetchtest` clean under ThreadSanitizer and passing with the statics in
  their section; the strict `-Wformat-truncation=2` build clean at -O2
  and -Os. Not built with ESP-IDF; not run on a board.
- **9005** `nvsh_list()`, `nvsh_stats()`, `nvsh_log()`: what is in the
  NVS partition. Defeatist's Podcast Index key went missing with no
  sign of what took it, and the partition -- 20 KB, shared by a
  launcher and every app the board runs -- is one nothing could list:
  an app's ELF cannot walk NVS (Defeatist's `nvsns.c` says so), and
  `nvsh_init()` erases the whole of it when it comes up full. Now
  `nvsh_list(ns, cb, arg)` walks every entry (or one namespace's) with
  IDF's iterator and hands each to a callback: namespace, key, type as a
  short name ("u8" ... "i64", "str", "blob", so IDF's enum stays out of
  the ABI), size, an integer's value, a string's or blob's FNV-1a and
  bytes -- valid during the call only, wiped and freed after it, with a
  flag for whether they are text (valid UTF-8, no overlongs, surrogates
  or C0/C1 controls but tab and newline). `nvsh_stats()` is NVS's own
  used, free, available and total entries and namespace count, which is
  what says a partition is filling. `nvsh_log(ns, contents)` writes the
  stats and a line per key to the console; with `contents` it adds what
  is text, quoted, `\n \t \" \\` escaped, cut at 160 bytes on a
  character boundary with "..." after, under a warning line that
  secrets follow -- the partition holds Wi-Fi and mail passwords, API
  secrets and the device's private key. Binary blobs, and strings with
  control characters, are never printed. The nvs section gains the
  three names, which is compatible, and says the two structs are its
  now. *Checked:* `make -C components/feckless_nvs_handler/test`, 112
  checks under ASan and UBSan, the fake NVS now with IDF's iterator,
  stats and type codes and an `ESP_LOGI` that keeps what it is given:
  every entry's type, size, value, hash and bytes as seen by the
  callback; one namespace, an empty one, stopping early, and no
  iterator left unreleased after any of them; the log without contents
  holding no secret, with contents holding them quoted and escaped, no
  binary or control-character value printed, the output valid UTF-8, a
  300-byte string of three-byte characters cut within 160 bytes on a
  boundary and a 300-byte ASCII one at exactly 160. `nvs_handler.c`
  compiles at -O2 with `-Wall -Wextra -Werror` against ESP-IDF v6.1's
  own `nvs.h`, and at `-Wformat-truncation=2 -Wformat-overflow=2` at
  -O2 and -Os. Not built with ESP-IDF; not run on a board.
- **9006** `gfx_draw_text_style()`: bold, heavy and italic text from the
  same glyphs, for Jinxed Writer's markdown. `GFX_STYLE_BOLD` draws a
  second pass a screen pixel right, `GFX_STYLE_HEAVY` two more (one and
  two pixels), `GFX_STYLE_ITALIC` shears each screen row a pixel right
  for every four above the baseline (the bottom of ark12's row 9), so
  descenders lean back. Advances, `gfx_text_w()` and columns are the
  unstyled ones: the glyph's empty column takes bold's extra pixels.
  Clipped by whole glyphs, no ellipsis. `GFX_STRIKE_Y()`/`GFX_STRIKE_H()`
  place a strikethrough over ark12's x-height (rows 6-7). Not added to
  `feckless_abi`'s exports. *Checked:* `make -C
  components/feckless_graphics_handler/test`, `test_style()` at scales 2
  to 5: no style draws what `gfx_draw_text()` does, bold and heavy add
  ink inside the advance, italic keeps the rows and leans an H right and
  a p's descender left of its cell, clipping by whole cells, the strike
  inside the x-height. Drawn to an image on the host and looked at. Not
  built with ESP-IDF; not run on a board.
- **9007** `gfx_draw_text_style()`'s bold offset is a font pixel, not a
  screen pixel: `GFX_STYLE_BOLD`'s second pass is `scale` screen pixels
  right, so a stroke is two font pixels wide at any size -- 9006's one
  screen pixel was a third of a stroke at scale 3 and barely showed.
  `GFX_STYLE_HEAVY`'s third pass is two font pixels over, one past the
  cell, so heavy letters can touch; italic's rows widen to match. Checked:
  `make -C components/feckless_graphics_handler/test`, `test_style()`
  with bold exactly `scale` wider than plain and heavy at most a font
  pixel past the advance; drawn to an image and looked at. Not built
  with ESP-IDF.
- **9008** Bold and heavy keep one-pixel gaps open, and heavy is spaced.
  Each added font pixel is drawn one screen pixel short where it would
  close a one-pixel gap, so m, w and @ stay open in bold and heavy, at
  full weight -- 9007 filled them. Heavy adds a font pixel between
  letters: its cells are `GFX_HEAVY_W(scale)`, measured by the new
  `gfx_text_w_style()`; bold's and italic's advances are unchanged.
  Arrived at by previews, the last of which is
  `components/feckless_graphics_handler/bold.png`, drawn by this code,
  and linked from the component's README. *Checked:* `make -C
  components/feckless_graphics_handler/test`, `test_style()`: heavy
  advances a font pixel more a glyph and stays inside its cells, bold and
  italic advance as plain, bold and heavy m keep both gaps open. Not
  built with ESP-IDF.
- **9009** `mailsend_with()`: a message with a file. With an attachment
  (name, MIME type, bytes) the message is multipart/mixed -- the body
  inline and 8bit as `mailsend()` sends it, so a reader shows it and a
  search finds it, then the file in base64, 76 to a line. The boundary
  is `=_feckless_` and a number base64 cannot hold, checked against the
  body. A name or type that could break the headers (a quote, CR or LF,
  a slash, a parameter in the type) is refused before a byte is sent.
  `mailsend()` is `mailsend_with()` with none, unchanged. Not in the ABI,
  as `mailsend()` is not. For Jinxed Writer's notes, sent with their
  `.md`. *Checked:* `make -C components/feckless_mail/test`, smtptest's
  new `test_attach()`, each script whole and a byte at a time: the
  multipart's headers and both parts, the body's dot stuffed, a body
  holding the first boundary taking the next, the base64 in lines of 76
  decoding to the same 200 bytes, no type as application/octet-stream,
  an empty file, and seven bad names and types refused with nothing
  sent; `warn` at -O2 -Werror. Not built with ESP-IDF; not run on a
  board.
- **9010** `mailsend_with()` takes any number of files: `att` and
  `n_att`, each file its own part after the inline body, in order. One
  bad name or type among them refuses the message with nothing sent. A
  signature change to 9009's function, which no release has had yet.
  For Jinxed Writer's notes with both their `.md` and their log.
  *Checked:* `make -C components/feckless_mail/test`, `test_attach()`:
  two files in order, the second's bytes (binary, 0x00 and 0xFF among
  them) back through its base64, three parts and one closing boundary;
  a bad name after a good one, and a count with no files, refused with
  nothing sent; 9009's cases again. Not built with ESP-IDF.
- **9011** `storage_list.h`: one folder's entries for a chooser, in
  `feckless_storage_handler`. Read in one pass with `f_readdir()`, so a
  file's size and date come with its name (Defeatist's `mediadir`
  reasoning: `stat()` per file reads a FAT folder from the top each
  time); the volume held with `storage_hold_brief()`, each FatFs call
  under the `STORAGE_IO_BACKGROUND` lease. `storage_is_hidden()`'s and
  FAT hidden or system entries left out, the app's filter deciding the
  rest and tagging what it keeps with a kind; folders first, then by
  name (case folded) or newest first, or the folder's own order. Rows of
  the app's own with `storage_list_add()`, pinned first in the order
  added (Avoidant's "Boot app2", Defeatist's cue tracks and podcast
  link); `storage_list_volumes()` for the volumes present. Entries and
  names on the heap, PSRAM first, in blocks that never move; up to `max`
  (4096 by default), with `truncated` set past it. A read error part way
  is `STORAGE_LIST_IO`, never the end of the folder. Its seven calls are
  added to the ABI's storage section, as the rest of the handler is --
  compatible, so storage_v2 still. *Checked:* `make -C
  components/feckless_storage_handler/test` (new; in CI): listtest on a
  real folder in /tmp under ASan and UBSan -- dotfiles, `._` sidecars and
  System Volume Information never offered, the filter's kinds, the three
  orders, pinned rows through each, max, a missing folder, the volumes,
  600 names of 200 bytes across several blocks; the test's copies of
  `storage_join_path()` and `storage_is_hidden()` compared with
  storage.c's. The FatFs half compiled at -O2 with `-Wall -Werror=all
  -Wextra -Werror=extra` against IDF release/v6.1's FatFs as
  `patch_fatfs.py` leaves it, with stub IDF headers. Not built with
  ESP-IDF; not run on a board.
- **9012** `feckless_chooser`: a file chooser over gfx and 9011's
  `storage_list.h`, built as `mailform` is -- the app's rectangle,
  colours and text size, `chooser_draw()`, and `chooser_key()` /
  `chooser_tap()` / `chooser_poll()` saying NONE, REDRAW, OPEN, CANCEL,
  or KEY for a key it has no use for (Jinxed's rename and delete). Rows
  of folders first, then files with size and date, the right column
  dropping the date, then the size, so a name keeps half the row; the
  path line, tail first; a scroll bar only when there is more than fits.
  Keys move, page, jump by first letter, open, and go back up onto the
  folder left; taps open a row, go up from the path line, and page from
  the bar. `root` keeps it in one folder, or lists the volumes; a folder
  that goes with its card is climbed out of. `decorate` adds the app's
  rows after each read and `colour` colours a row by the filter's kind:
  enough for Avoidant's menu, Spurious's dictionary list and Jinxed
  Writer's file mode; Defeatist keeps its browser and takes only 9011.
  Linked into an ELF; its gfx calls are the core list's, its libc calls
  already exported. *Checked:* `make -C components/feckless_chooser/test`
  (new; in CI): choosertest over the real `storage_list.c` on a folder
  in /tmp, gfx recorded, under ASan and UBSan -- each key and tap, back
  out onto the folder left, root never left, a card gone, a file deleted
  under the selection, pinned rows, and what is drawn at three widths;
  `warn` at -O2 -Werror. Two of its checks were seen to fail against
  deliberately broken code. `make preview` draws Jinxed's and Avoidant's
  pages by the real gfx.c, in the component's README. Not built with
  ESP-IDF; not run on a board.
- **9013** Radio down without a false SDMMC error. IDF 6's legacy
  `sdmmc_host_deinit_slot()`, which esp_hosted's SDIO port calls for the
  radio's slot 1, always tries to delete the shared SDMMC controller as
  well. With the card on slot 0 the delete is refused, which is right,
  but `sd_host_sdmmc.c` first logs `E SD_HOST:
  sd_host_del_sdmmc_controller(417): host controller with slot
  registered`, and the function then returns ESP_OK "for backward
  compatibility". Every `wifi_stop()` printed it; Jinxed Writer's boot
  NTP made that every power-on. `wifi_stop()` now sets the `SD_HOST`
  tag to silent around `esp_hosted_deinit()` alone and restores its
  level after. Read from IDF release/v6.1's `legacy/src/sdmmc_host.c`
  and esp-hosted-mcu v3.0.10's `eh_host_port_sdio.c`. *Checked:* not
  compiled -- wifi.c needs esp_hosted's and esp_wifi's headers; `make -C
  components/feckless_network_handler/test` passes, though it does not
  build wifi.c. Not built with ESP-IDF; not run on a board.
- **9014** The RX8130's alarm, and the charger's QC line. `rtc8130.h`
  gains `rtc8130_alarm_take()` (was AF set; AF cleared, AIE off),
  `rtc8130_alarm_arm(secs)` (minute and hour from the chip's own
  counters plus `secs`, rounded up to the minute, the day ignored; AF
  cleared, the time written, AIE set) and `rtc8130_alarm_off()`, all
  under the driver's lock, TIE, UIE and TE kept off -- the registers and
  the order Jinxed Writer's spec section 2 measured. `tab5io_init()`
  now also takes P5 of 0x44, nCHG_QC_EN, out of high-Z and drives it
  low, 50 ms before CHG_EN, as M5Tab5-UserDemo's
  `bsp_io_expander_pi4ioe_init()` / `setChargeQcEnable(true)` /
  `setChargeEnable(true)` does; it was left floating. *Checked:*
  rtc8130.c and tab5io.c compiled with `-O2 -Wall -Werror=all -Wextra
  -Werror=extra` against stub IDF headers. Not built with ESP-IDF; not
  run on a board.

### 9xxx -- IDF 5.x support removed; the ABI's `_ctype_`

The libraries build on ESP-IDF 6.1 only now (the player and the launcher
do), so the 5.x paths are gone:

- **ABI:** `exports.txt` lists `_ctype_`, not `_ctype_b`. `_ctype_b` is
  IDF 5.5's newlib name; IDF 6.1's newlib references `_ctype_`, so an
  app's ELF that used `<ctype.h>` failed the abicheck naming it. The
  crypto section drops Mbed TLS 3.6's names (`mbedtls_sha256` and the
  `feckless_abi_crypto_mbedtls3` marker); the `@when` filter stays, with
  only `mbedtls 4` in use. The 5.5-only shims in `feckless_abi.c`
  (`__issignalingf`, `_uart_set_pin6`) are removed: 6.1 supplies both.
- **Mbed TLS:** `feckless_cert.c`, `feckless_mail`'s `mailsend.c`,
  `wifi_psk()` and `feckless_abi_crypto` are PSA only.
- **IDF:** `lcd.c`, `storage.c`, `wifi.c` and `msc_host_vfs.c` take the
  6.x calls without `ESP_IDF_VERSION` tests; `usb_host_msc` always uses
  the block-device path (`diskio_usb.c` is deleted); the usb manifests
  need `idf >=6.1` and `espressif/usb` unconditionally (the linux-target
  test path stays); CI's fatfs patch check runs on `release/v6.1` only.
- Version 0.9.11 for every component.

*Checked:* `filter_test.cmake` passes. *Not checked:* any of the C,
which is not built here; a launcher build on 6.1 with the renamed export.

### 9xxx -- `__issignalingf` back in `feckless_abi.c`

The patch above removed the weak `__issignalingf` on the belief that
IDF 6.1 supplies it. It does not: the exports table still names it (an
ELF built with the 6.1 toolchain imports it), and a host link on IDF 6.1
(riscv32-esp-elf esp-15.2.0, newlib) stops with
`feckless_abi_syms.c.obj: undefined reference to '__issignalingf'`. The
shim is restored, weak, as it was. `_uart_set_pin6` stays removed: the
link did not ask for it, and 6.x has it.

*Not checked:* a link on IDF 6.1; the C was not built here.

### 9017 -- the feckless ABI is picolibc's

IDF 6 builds with picolibc; Defeatist alone selected newlib
(`CONFIG_LIBC_NEWLIB=y`, its 8134), because an app's `errno` was a
thread-local and ld refuses one in a shared object: `R_RISCV_TPREL_HI20
against errno can not be used when making a shared object`. This makes the
ABI picolibc's, so no launcher or app needs the override.

- **errno:** `feckless_abi` adds `-D__PICOLIBC_ERRNO_FUNCTION=__errno` to
  every component's compile (`idf_build_set_property(COMPILE_DEFINITIONS
  ... APPEND)`, as IDF's pthread component does for its own). `errno` is
  then `(*__errno())`, and `__errno` was already in `exports.txt`. IDF adds
  the same definition itself on `release/v6.1`, but the v6.1 tag does not
  have it (checked: the tag's `esp_libc/project_include.cmake` has no
  `__PICOLIBC_ERRNO_FUNCTION` line); an identical second `-D` is not a
  redefinition. **Not for `esp_libc`:** the tag's `esp_libc/src/picolibc/
  errno.c` has no `#undef errno` before `__thread int errno` (release/v6.1
  does), so with the definition it does not compile ("function '__errno'
  is initialized like a variable"; Avoidant's v0.2.0-pre10). `feckless_abi`
  adds `-U__PICOLIBC_ERRNO_FUNCTION` to esp_libc's target, deferred to the
  end of the project's CMakeLists because the target does not exist until
  esp_libc's own is read; `esp_libc` is then what the tag builds alone, and
  `__errno()` there returns the address of the one variable. Not built with
  ESP-IDF here: the generated compile line was checked on a stand-in
  project (`-D` before `-U`, `-U` wins).
- **Configuration check:** `feckless_abi` stops the configure on
  `CONFIG_LIBC_PICOLIBC` not set, for the launcher and the app alike: a
  `FILE`, the ctype table and `errno` are the library's, and the two sides
  must be one library.
- **ABI names:** `_ctype_` is out, `_ctype_b` is in (picolibc's table;
  `_ctype_` is a macro for an offset into it, so there is no such symbol
  for the table to name). `toupper`, `fputc` and `stdout` are in:
  picolibc inlines `putchar(c)` as `fputc(c, stdout)` into the app, so an
  app that calls `putchar`, which `exports.txt` has always listed, imports
  both. All additions but `_ctype_`; an ELF built against newlib's names
  is refused by esp_elf for `_ctype_`, by name, before any of it runs. The
  ABI version stays `feckless_abi_v1`, as it did for 0.10.0's change of
  `_ctype_b` to `_ctype_`: bumping it is for the maintainer to decide, and
  the configuration check above already stops a newlib app being built.
  `__issignalingf` stays in the table (picolibc's libc defines it; an old
  ELF may import it).
- **Comments** that described newlib are 9018's.

*Checked* with riscv32-esp-elf 15.2.0 (`esp-15.2.0_20251204`) and its
picolibc: `errno` compiles to `tprel` references without the definition and
to a call of `__errno` with it (-O0 to -Os, `-fpic`); a file using every
ctype function, `strcasecmp`, `snprintf`, `sscanf`, `strtod`, `puts`,
`putchar` and the rest of the libc section imports `_ctype_b` (below -Os;
-Os inlines ctype), `toupper`, `fputc` and `stdout` and nothing else
outside `exports.txt`; the generated table compiles; every name in the
libc and libm sections is defined by that picolibc, `__errno` and
`settimeofday` aside, which IDF's libc supplies. *Not checked:* an IDF
build, a launcher or an app link, a board.

### 9018 -- comments that said newlib

`storage_io.c` and `feckless_image_handler`'s CMakeLists.txt described
newlib's stdio and `int32_t`. picolibc's `fread()` on a bufio stream does
the same thing the slicing relies on (a request of at least the buffer's
size bypasses it; a smaller one goes through it), and `int32_t` is `long`
on this toolchain's picolibc too (checked: `__builtin_types_compatible_p`).
Comments only; no behaviour changes. The `stdio would use ... (st_blksize)`
log line is as it was: under picolibc the figure is the VFS's, not what
stdio would have chosen.

### 9019 -- a USB keyboard, as key events (`kbd.h`), from Jinxed Writer

Jinxed Writer's keyboard driver -- `kbd.c`, `hidrpt.c` and `kbdq.h`, with
their two host tests -- moves into `feckless_drivers` unchanged, so that a
launcher has it to answer a boxed app's keyboard (the next patch) and an
app that is not boxed can use it as Jinxed did. It is its own USB host
client: every boot keyboard (class HID, subclass boot, protocol keyboard)
is claimed and put into boot protocol, its reports diffed into press and
release events on a queue, a release always room for (Jinxed's
u-jinxed-0020), an Apple keyboard told by its report descriptors (0025),
Command or Ctrl the shortcut key by which (0027, 0028). `kbd_init()`
registers it with `usbhost.c`, before or after the port is up.

`hid.c` claimed boot keyboards too, for three media keys, and the first
of the two clients to claim an interface would have had it. Now `hid.c`
leaves a boot keyboard alone once `kbd_init()` has registered
(`kbd_claims_boot()`), and keeps the rest: a headset's remote, a
keyboard's consumer-control interface. A launcher that never calls
`kbd_init()` is as before.

*Checked:* `test/`'s hidrpttest and kbdqtest pass, kbdqtest's old policy
still failing as it did on a board; kbd.c, hidrpt.c and hid.c compiled to
objects with ESP-IDF 6.1.1's compiler and IDF's component flags. *Not
checked:* `idf.py build` (the component registry is not reachable from
the session); a board.

### 9020 -- the keyboard in a box

A boxed app gets the keyboard 9019 put in `feckless_drivers`:
`feckless_box_calls` answers `kbd_init`, `kbd_get`, `kbd_present`,
`kbd_apple` and `kbd_ascii` (`src/box_kbd.c`). `kbd_init` registers kbd.c
once and for good; `usbhost.c` takes a class before or after the port is
up (cycling VBUS for a late one), so it does not matter who started the
port. `kbd_get` waits on kbd.c's queue in 100 ms slices, as box_rtos.c's
queue waits do, so an app being stopped is not held in a host call, and
writes the event into the app's `kbd_event_t` (one layout on both
sides; a pointer that runs out of the box gets nothing). At the app's end
the queue is emptied, so the next app is not handed keys typed for this
one.

`exports.txt` gains kbd.h's six names, as `feckless_drivers`' whole public
API is listed there (`tools/feckless_exports.py`): adding names, so v1
still. `boxcalls_names.txt` is regenerated from the table (five more).

*Checked:* feckless_box_calls' host tests, with a new case for the five
calls (before and after `kbd_init`, the event's fields, a pointer at the
box's edge, the queue empty after the end); box_kbd.c and box_calls.c
compiled with ESP-IDF 6.1.1's compiler and IDF's component flags. *Not
checked:* `idf.py build`; a board.

### 9021 -- mailsend() in a box

`mailsend()` speaks SMTP over lwIP's sockets and Mbed TLS, neither of which
a box hands an app, so a boxed app could keep an account (`mailcfg`, its
NVS) and draw its form (`mailform`) but not send. Now, in an ELF built
for a box, `feckless_mail` compiles `src/mailsend_box.c` in place of
`mailsend.c` and `mailsmtp.c`: `mailsend()` and `mailsend_with()` put their
arguments in one request (`mailsend_box.h`; eight arguments with a 64-bit
date would not fit a call's seven registers) and import
`feckless_box_mailsend`, a new name in the box section. The swap is made
at the end of the top-level CMakeLists.txt, as `feckless_box_libc`'s is,
since `feckless_abi_box_elf()` marks the build after the components have
run. A firmware, or an ELF not built for a box, compiles what it did.

`feckless_box_calls` answers it (`src/box_mail.c`) with the launcher's
own `mailsend_with()`, where the launcher links `feckless_mail`
(`idf_component_optional_requires`; an empty table otherwise, and an app
that imports the name is refused by it). Every pointer in the request is
checked against the box and everything it names copied into one block of
the launcher's heap before the send starts -- the account, subject, body,
and up to eight attachments' names, types and bytes -- so nothing of the
app's is read once it has started; the block is wiped after (the
password). The send runs on a task of its own with an internal stack of
`MAILSEND_MIN_STACK` + 4 KB, since a host task's 8 KB stack can be PSRAM;
the app's thread waits for it in 100 ms slices, and an app being stopped
stops waiting while the send runs to its end and frees itself. Unlocked:
a send takes seconds.

The account now passes through the app's memory, which the old Jinxed
split kept out of its box. A launcher-run app has to hold its own
account, as Defeatist already holds its Wi-Fi passwords.

*Checked:* feckless_box_calls' host tests, with a new case (the copies
handed to `mailsend_with()`, the result copied back, too many attachments
and an attachment past the box refused without a send);
`boxcalls_names.txt` regenerated (one more); box_mail.c and
mailsend_box.c compiled with ESP-IDF 6.1.1's compiler and IDF's component
flags. *Not checked:* `idf.py build` (so neither the swap in a real box
ELF's configure nor its two checks); a board.

### 9022 -- the wake alarm in a box; strlcat in an app

Two gaps a whole boxed Jinxed Writer runs into. `rtc8130_alarm_take`,
`_arm` and `_off` (9014: the RX8130's alarm, which powers the Tab5 back
on) are answered beside the RTC's other four in `box_audio.c`, and
`exports.txt` gains them -- they were missing from its feckless_drivers
list since 9014. Which firmware an alarm wakes into is the board's boot
order, not the box's: under a launcher it is the launcher. And `strlcat`
joins `strlcpy` in what `feckless_box_libc` copies out of picolibc's
`libc.a` into an app (`picolibc_names.txt`, `inapp.txt`); picolibc has it.

*Checked:* feckless_box_calls' host tests with the three calls;
`boxcalls_names.txt` regenerated (three more); `strlcat` defined in IDF
6.1.1's picolibc `libc.a`. *Not checked:* `idf.py build`; a board.

### 9023 -- the way back to the launcher, from a box

`feckless_launcher` answers "is there a launcher above this firmware" from
the partition table, and goes back to it by picking the factory slot or
restarting. A boxed app has no table and cannot restart the board, so
Defeatist faked `esp_ota_*` and `esp_partition_*` in its `absent.c` and
overrode `feckless_launcher_before_restart()` to say so as it ended -- one
app's workaround, which every other app would have had to copy.

Now, in an ELF built for a box, `feckless_launcher` compiles
`src/launcher_box.c` in place of `src/feckless_launcher.c` (chosen at the
end of the top-level CMakeLists.txt, as feckless_mail's swap is). It leaves
`feckless_launcher_kind()` and `feckless_launcher_present()` undefined --
imports, two new names in the box section -- and its
`feckless_launcher_exit()` calls the weak `before_restart` hook, ends the
app with `feckless_box_end_wish(FECKLESS_BOX_WISH_LAUNCHER)`, and returns
if nothing is above. `feckless_box_calls` answers the two
(`src/box_launcher.c`) from the launcher's own table where it links
`feckless_launcher`: Avoidant is HOSTED, an app's own .bin flashed alone is
NONE (so the app hides its exit), one installed in a launcher's slot is
SLOT. A launcher without the component answers HOSTED: whatever loaded the
box is a launcher. The launcher acts on the wish: Avoidant's menu comes
back of itself; an app's own .bin calls its real `feckless_launcher_exit()`.

Defeatist's fakes stop being reached once it builds with this (its
`feckless_launcher` is the box's then); its override is still called.

*Checked:* feckless_box_calls' host tests (the two answers, HOSTED with no
feckless_launcher linked); `boxcalls_names.txt` regenerated (two more);
both sources compiled with ESP-IDF 6.1.1's compiler and component flags.
*Not checked:* `idf.py build`; a board.

### 9024 -- branches and tags, written down

`CLAUDE.md` gains "Branches and tags": patches go to the release branch,
`v0.13.x`, and a point release (`v0.13.1`, ...) is tagged there, where the
bump workflow then commits; what counts as breaking (a name removed, a
signature or exported struct changed, a component removed or renamed, a
Kconfig an app must set) starts the next minor release, `v0.13.x` merged
into main and `v0.14.x` branched from it before `v0.14.0`; the commands
for both. The numbering paragraph says the 9000s go on in v0.13.x, and
the `umode` paragraph that the branch has merged. `README.md`'s "Using
them" says to pin a tag and what a point release promises. Text only.

### 9025 -- the fonts as PSF2 files, and the built-in subset

`tools/gen_psfu.py` writes the fonts as PSF2 (`.psfu`, the Linux console
format) into `feckless_graphics_handler/fonts/psf/`, one file a source
font and cell width: `ark12-half` (768), `ark12-full` (20,211),
`galmuri11-full` (11,266 Hangul), `supplement-half` (`ipa12.py`'s 88 IPA
glyphs), `supplement-full` (U+E000, the 3/2) and `arabixel` (226, with its
advances in a block between the 32-byte header and the glyphs, which
`headersize` lets other readers skip); with `SHA256SUMS` and copies of the
three licences, so the directory is what a release carries. It reads the
committed tables, not the sources, so the files are those tables' glyphs.
The same run writes `fonts/ark12_min/` -- ark12's own format, 362 glyphs:
Latin through Extended-A, U+2010-2027, U+2030-203A, the vulgar fractions
and U+E000 -- and `include/gfx_fontfiles.h`, the files' names, sizes,
sha256s and licences for an app to fetch them by. Data and tooling only:
nothing is built from it until 9026.

*Checked:* every `.psfu` decoded back (a Python reader written apart from
the writer) is `ark12.c`'s glyphs exactly, all 32,334 accounted for;
`file` names each as "PC Screen Font v2 data" with the right count and
cell.

### 9026 -- fonts from the card: CONFIG_FECKLESS_GFX_FONT_FILES

A launcher's option, off by default, so nothing changes for anyone who
does not set it. On, `feckless_graphics_handler` builds `fonts/ark12_min`
in place of `fonts/ark12` (the include directory switches with it, so
`ark12.h`'s sizes are the table's) and an empty arabixel table
(`src/arabixel_none.c`; shaping needs no glyphs), and `src/fontfiles.c`
draws the rest from 9025's PSF2 files. `gfx_font_load(dir)` reads each
file `gfx_fontfiles.h` lists that is in `dir` into PSRAM, checks it is
PSF2 with a Unicode table, 12 rows and the width its name says, and
builds one sorted index of every codepoint (earlier file wins a
duplicate); a load builds the new set unlocked and swaps it in under a
mutex that each lookup holds for the copy-out. `gfx.c`'s `glyph_for()`
asks it after ark12 and arabixel, before notdef; a notdef drawn while a
file is missing is remembered as `gfx_font_wanted()`, cleared by a load or
`gfx_font_wanted_clear()`. `gfx_font_loaded()` is a mask over
`gfx_font_files[]`. With the option off the four are stubs.
`GFX_FONT_TAG` ("v" and this component's version) is a public compile
definition, for the release URL.

**Not a break.** exports.txt gains the four names (compatible), and
`ark12_*`/`arabixel_*` stay: with the option they are the small tables,
which an app reading them inline gets -- the Kconfig help says so, and
that such an app must be built with the same setting. The box answers the
four (`gfx_font_load` locked, it reads the card; the rest unlocked), and
`boxcalls_names.txt` has them.

*Checked, on a host:* `make -C components/feckless_graphics_handler/test`,
the new `fonttest` among them, under ASan/UBSan: Latin draws without
asking, 中 asks for U+4E2D; after `gfx_font_load("../fonts/psf")` every one
of the full tables' 32,334 ark12 and 226 arabixel glyphs comes back from
the files with the same rows, width and advance; a missing Galmuri and a
damaged halfwidth file still load the rest, with
`ESP_ERR_INVALID_RESPONSE`, and Hangul asks again. `make -C
components/feckless_box_calls/test` passes. *Not checked:* an IDF build,
or a board.

### 9027 -- each release carries the font files

`bump-version.yml` gains a `fonts` job after `bump`: it checks out the
tag (now on the bump commit), runs `sha256sum -c` over
`fonts/psf/SHA256SUMS`, creates the tag's release if there is none, and
uploads the six `.psfu` files, `SHA256SUMS` and the three licences with
`--clobber`. That is the URL `gfx_fontfiles.h` gives,
`GFX_FONT_URL_BASE GFX_FONT_TAG "/" name`. *Not run:* it needs a tag
pushed; the first tag after this is its test. Tags before it have no
assets, so an app built against one cannot fetch fonts from it.

### 9028 -- the fonts job says when a tag has no fonts

v0.13.1's run failed at "start process '/usr/bin/bash' with working
directory .../fonts/psf: No such file or directory". 9025-9027 had been
pushed to main, and the tag to main's head, so the run used main's
workflow -- with the fonts job -- while `bump` found `v0.13.x`, bumped it
and moved the tag there, to a commit without `fonts/psf`. The job's
checkout of the moved tag had no such directory, and `working-directory`
fails the step before it runs. The check now runs in the release step,
which says so and succeeds when the directory is not there. The remedy
for v0.13.1 is not here: 9025-9028 go on `v0.13.x`, as CLAUDE.md's
"Branches and tags" says patches do, and the next tag (v0.13.2) carries
them. *Checked:* the YAML parses. *Not run.*

### 9029 -- one branch: main

9024's release branches go: `v0.13.x`, `v0.11.x` and `umode` are deleted
on the remote, and every patch and tag is on main. `CLAUDE.md`'s
"Branches and tags" becomes "One branch: main" (point and minor releases
are both tags on main; no branches), the numbering paragraph says the
9000s are on main, and `README.md` says to pin a tag or follow main --
Defeatist follows main, with its lock recording the commit. The bump
workflow needed no change: with no `vX.Y.x` branch it already commits to
the default branch. Text only.

### 9030 -- feckless_console: Avoidant's console, for any firmware

Avoidant's line console and YMODEM receiver, moved here so an app's own
standalone `.bin` can take files over the cable too -- Errant Moving
Map's, beside the map, for the `.pmtiles` it reads. Avoidant's console.c,
ymodem.c, vol.c, xfer.c and sha256.c become `src/console.c`,
`src/ymodem.c`, `src/paths.c` (fcon_path(), alone so the host test checks
it) and `src/sha256.c`; the commands, the raw FIFO reads during a
transfer and the `.part`-then-rename writes are as they were.

What was Avoidant's own comes in through `fcon_config_t`: the title, more
`version` lines (its "ABI feckless v1"), its own commands (install, boot,
reboot), the lock around volume work (its work_lock), the log level, and
the task's core and priority. `version` now ends with `CONSOLE feckless
1`, so a host knows the command set whatever the title. Two changes: the
logs are turned off before `READY` rather than after it -- a firmware
that keeps them on, as Errant does, could otherwise put a line between
`READY` and the first block -- and back on after the last reply. The
SHA-256's names carry `fcon_`, so a firmware with its own links both.

Host: `test/`, 16 path checks under ASan and UBSan, and Avoidant's
run.sh (rx_host against lrzsz 0.12.21's sz, now with a stdio stand-in
for the card writer that Avoidant's u-avoidant-0013 left its test
without): YMODEM and YMODEM-G batches, an empty file and one over 1 MB,
-f, a cut transfer leaving nothing. CI installs lrzsz for it. Device:
the four sources compiled with -c for the P4 at -Og, -Os and -O2, -Wall
-Wextra -Werror, against ESP-IDF 6.1.1's headers and its riscv32-esp-elf
15.2.0; not linked into a firmware here.

### 9031 -- feckless_console: a reply is never split by a log line

Seen writing Avoidant's and Errant's sides of 9030, before either ran it:
beside an app that keeps logging, a reply line could be torn. fcon_reply()
wrote a line as a vprintf and a putchar, two calls another task's printf
could fall between; and a log line from the app could land inside a
reply, or the reply inside the log line's prefix and message, which the
web flasher reads as a damaged "ECHO" and blames on a second program
holding the port. Now a reply is one fwrite, and the logs are off while a
command answers -- from its line arriving to its last reply -- and back
as they were after; rb still turns them off for its whole transfer.
Between commands the logs go on as the firmware set them.

Host: test/ unchanged and passing. Device: console.c compiled for the P4
at -Og, -Os and -O2 against ESP-IDF 6.1.1, -Werror; not run.

## The `umode` branch

Work toward running an app's ELF in RISC-V user mode, so that what the
feckless ABI lets an app call is something the hardware enforces and not
only the symbol table. Numbered `u-feckless-NNNN` (CLAUDE.md), applied to
the `umode` branch. Nothing here changes `feckless_abi_v1` or the way a
launcher runs an ABI v1 app today: that stays the trusted path.

### u-feckless-0001 -- opens the branch: what is known, what is not

Documentation only; no code, nothing built.

**Where it starts from.** NevynUK/ESP32-P4-Protected-Mode-Sample (MIT,
Mark Stevens; read at its 6225988) runs unprivileged code on a Tab5
(ESP32-P4 v1.0, ESP-IDF 5.5.4) under stock FreeRTOS: `mret` into U-mode,
`ecall` as the only way back, and eight windows migrating between both
cores, each hosted by an ordinary task. Its trap vector only records the
trap; the host task then services the syscall, so a syscall may block. It
takes the PMP over: `CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE=n`, so
IDF does not lock an entry that gives U-mode read/write over DRAM, and its
own unlocked entries bind U-mode but not M-mode. Code taken from it keeps
its copyright notice. Its documentation is the reference for the
per-hart state, the CLIC threshold and `mcause`/`mstatus.MPP` traps.

**What does not carry over as it is.**

- *PSRAM.* The sample grants all of it to U-mode. Launchers and shims here
  run their own code and rodata from PSRAM (`SPIRAM_XIP_FROM_PSRAM`), and
  esp_elf loads an app into the general PSRAM heap. An app needs one
  aligned PSRAM block for image, heap and stack, and only that block is
  granted; the loader allocates it.
- *Every export is a call across the boundary.* U-mode cannot call
  FreeRTOS, the heap, gfx, FatFs or sockets. Each name in `exports.txt`
  and the sections would be an `ecall` stub in the app's table, with a
  dispatcher that checks the pointers against the app's block. libm,
  libgcc and the string functions are better linked into the app than
  trapped. That is a new ABI, `feckless_abi_v2`, and rebuilt apps.
- *Callbacks and tasks.* A task entry, a timer or an HTTP handler is the
  kernel entering U-mode for the app: a host task and a window each.
- *Preemption.* The sample masks interrupts for the whole window, so a long
  computation between syscalls delays the tick on its core. Real apps
  (an FFT, a JPEG decode, a game loop) need U-mode to be preemptible,
  which means the FreeRTOS trap path understanding U-mode.
- *Narrower grants.* The sample gives U-mode execute over all IRAM text,
  leaves the apps able to touch each other, and un-routes IDF's stack
  guard interrupt on both cores. DMA masters (camera, JPEG, DSI) are not
  under the PMP; peripheral registers stay outside every grant.
- *Versions.* Verified on IDF 5.5.4 and a v1.0 chip; this repository is on
  IDF 6.1 and the Tab5s report v1.3. Both are the pre-rev3 CLIC.

**Intended order**, to be revised by what the board says: a
`feckless_umode` component with the PMP take-over and the user entry; the
app's PSRAM block; a stub and dispatcher generator from `exports.txt`;
about ten calls (`gfx_fill_rect`, touch, delay, `printf`, exit); a spike
in one app's standalone shim; only then a launcher. The kernel is one
component that launchers and shims both link, so the same ELF is run the
same way in either.

*Not checked:* anything above on a board or with ESP-IDF 6.1; the
sample was read, not run.

### u-feckless-0002 -- `feckless_umode`: user mode and the PMP grants

A new component, `components/feckless_umode`, at the siblings' version
(0.10.3). The code is the sample's (0001), moved here and reduced to what
every user of it needs; nothing dispatches a syscall yet.

- `src/umode.S`, `include/feckless_umode.h`: the sample's, with the public
  names prefixed (`feckless_umode_*`, `FUMODE_*`) so they cannot meet IDF's
  `riscv/csr.h`. `umode_pmp_grant_extram()` is gone: it patched two entries
  beside the ones IDF locks, which this component requires not to exist.
  `NOTICE` says where it came from. The sample's files are marked Apache-2.0
  and its LICENSE file is MIT; the files keep their mark and the licence text
  is `LICENSE.Apache-2.0`. Which was meant is the author's to say.
- `feckless_umode_pmp_plan()`: grants (range, R/W/X) to the sixteen pmpaddr
  values and four pmpcfg words, as TOR pairs, nothing locked; at most eight
  grants, 4-byte multiples, W only with R. No CSR is touched, so it is a host
  test. Where grants overlap the earlier one wins (lowest matching entry).
  The sample's fixed IRAM/pool/PSRAM grants are not carried over: the caller
  chooses, and the PSRAM one in particular must be the app's block and not
  all of PSRAM (0001).
- `feckless_umode_pmp_apply()`: the plan, written on every core and read
  back. Per core, with interrupts masked so the task cannot move between the
  write and the read-back; a core the first call did not reach is reached by
  `esp_ipc_call_blocking()`. A read-back that differs (a locked entry, or a
  PMP coarser than 4 bytes) is `ESP_ERR_INVALID_STATE` and a log line, not a
  grant that is not the one asked for.
- `feckless_umode_ctx_init()`: a context ready to run.
- `CMakeLists.txt` stops the configure on
  `CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE=y`.

*Checked:* `test/umode_plan_test.c` on the host under ASan and UBSan (empty,
one, two and eight grants, every rejection, outputs untouched on an error,
the context); `make asm`: `umode.S` assembles with clang for riscv32, stack
guard off and on, against stand-in headers for the guard's macros;
`make compare`: the instructions of `feckless_umode_enter`, the trap entry,
the CSR reads and `pmp_program` are the same as the sample's umode.S, both
guard settings (and a changed `slli` in the trap entry is reported, so the
comparison is not vacuous; the first version of it stopped at the local
labels and would have passed that change). `umode_pmp.c` was parsed against
stand-in headers, which found a missing `<stdbool.h>`.

*Not checked:* an ESP-IDF build of any of it, with 5.5 or 6.1 (the include
paths for `esp_private/hw_stack_guard.h` and `esp_ipc.h`, the `PRIV_REQUIRES`
list, `portSET_INTERRUPT_MASK_FROM_ISR` in an IPC callback); a board.

*Not done, and needed before a window runs:* the stack guard's interrupt
source is shared by both cores' monitors, so it has to be un-routed on every
core at start-up (sample, hard-won-lessons 3.5) or a user's stack overflow
panics the other core; ESP-IDF then no longer panics on an M-mode stack
overflow. That, the host loop that services the traps, and the first
syscalls are 0003.

### u-feckless-0003 -- the host loop, the first syscalls, the guard's interrupt

What runs a context, as far as it can be run without ESP-IDF, and the one
start-up step it needs from ESP-IDF.

- `feckless_umode_run()` (`umode_run.c`, no ESP-IDF in it): enter, then in
  this order read the stack guard's verdict (independent of the trap that
  ended the window, so first), re-enter after an interrupt, service an
  `ecall` (pc stepped past it, the result in a0), or end on anything else
  with the cause, `mtval` and pc. What it needs from the RTOS comes in
  through `feckless_umode_ops_t`, so the test runs the loop as it is against
  a scripted stand-in for `feckless_umode_enter()`.
- Syscalls (`feckless_umode_sys.h`): NOP, WRITE, DELAY_MS, YIELD, EXIT,
  GETCORE; a7 the number, a0..a6 the arguments, a0 the result. The sample's
  PUTS is not carried over (WRITE is the counted form) and the numbers are
  this component's own. From 16 up the window's `ext` function takes the call,
  and may retire the program; that is where gfx, files and the rest come in
  later. A call the host cannot answer is `FECKLESS_SYS_ERR_BADNR`; a pointer
  outside the window's range is `FECKLESS_SYS_ERR_FAULT`, which is
  recoverable (pc is still stepped), unlike a privilege violation or a stack
  excursion, which end the window.
- `feckless_umode_range_ok()` / `_strlen()`: pointers from the program are
  checked against `[lo, hi)` with no addition that can wrap. The sample did
  the same per slot; here the range is the window's, which is to be the app's
  one PSRAM block (0001), so the check and the PMP grant are the same range.
- `feckless_umode_run()` refuses a window whose own memory overlaps `[lo, hi)`:
  the saved registers and pc must not be the program's to rewrite.
- `feckless_umode_guard_unroute()` (`umode_idf.c`): the stack guard's one
  interrupt source taken out of every core's routing, as the sample does once
  at start-up, with the same price stated in its header: ESP-IDF no longer
  panics on an M-mode stack overflow on either core.
- `feckless_umode_run_default()`: the loop on FreeRTOS. The `ecall` stubs a
  program uses are header-only (`feckless_umode_syscall*`, inline asm), so
  they sit wherever the program's own code does.

*Checked:* `test/umode_run_test.c` on the host under ASan and UBSan: the range
check at and beyond its edges including wrap; strlen; every syscall, with the
results as the program would read a0 on resume; a rejected pointer reaching no
console write; the ext hook, including retiring; interrupts and core moves
counted without stepping pc; a fault ending the window unresumed; the stack
verdict taking precedence over an ordinary syscall; every refusal. Three
changes to `umode_run.c` (pc stepped by 8, range off by one, interrupts not
counted) are each caught. `make asm`: the user stubs compile to an `ecall`
with the number in a7. `umode_idf.c` was parsed against stand-in headers.

*Not checked:* an ESP-IDF build (the include for `ETS_INVALID_INUM`,
`esp_rom_route_intr_matrix()`'s signature); a board; two windows at once.

*Still to do before an ELF runs in it:* nothing yet puts a program in a
granted block, so there is no program to enter -- the app's PSRAM block, its
loader, and the table of `ecall` stubs for `esp_elf` are 0004. Interrupts
stay masked for a whole window, so long computation between calls delays the
tick (0001).

### u-feckless-0004 -- the box: an app's ELF loaded into one granted block

What 0003 lacked: a program to enter. An ELF is relocated into one block of
PSRAM, its imports resolved to `ecall` stubs in the same block, and that block
granted to U-mode and nothing else.

- `umode_box.c` (no ESP-IDF): the box. One block, the top `stack` bytes the
  program's stack, the rest a first-fit heap with 16-byte alignment. **The
  allocation table is the host's** (`feckless_box_t`, in internal RAM), not
  headers in the block: the program can write all of the block, and a header
  there would be a pointer it could aim the host's allocator with. A free or
  realloc of anything that is not exactly a live allocation's start is
  refused. 256 allocations at most.
- The stubs: `addi a7, x0, 16+i; ecall; ret` each, then an exit stub
  (`SYS_EXIT 0` and `j .`) that every constructor and the entry return to.
  Written as words by the host; `addi`'s immediate caps a table at 2031 names.
- `umode_calls.c` (no ESP-IDF): the table an embedder gives -- a name and a
  handler, or a name and data copied into the box at load (version symbols
  such as `feckless_abi_v1`: the program reads its own copy) -- and the
  window's ext hook over it. `feckless_umode_heap_calls`: malloc, calloc
  (overflow-checked), realloc, free, heap_caps_malloc (caps ignored), over the
  box.
- `umode_load.c`: `-Wl,--wrap=esp_elf_malloc,--wrap=esp_elf_free` on the
  component's link. While a box loads, every esp_elf allocation is the box's,
  so text, data and esp_elf's own buffers land there; otherwise they pass
  through to the real ones, so the trusted path is unchanged. Read in
  elf_loader 2.1.0 (esp-iot-solution 5fbb259): `esp_elf_malloc` is not weak
  (hence the wrap); `esp_elf_request()` runs preinit/init and the entry in
  M-mode, so it is not called -- the arrays are read once and each function
  run in its own window; `esp_elf_deinit()` runs fini in M-mode, so
  `fini_count` is cleared first; on the P4 `CONFIG_ELF_LOADER_BUS_ADDRESS_MIRROR`
  is off, so text runs where it was allocated and one grant covers it; and the
  P4's flush after relocation is a full D-cache write-back and I-cache
  invalidate, which covers the stubs written before it. The symbol table is
  registered with esp_elf for the load. An import that resolved to a host
  address anyway (another table still registered) would fault on use: the
  host's code is not granted.

*Checked:* `test/umode_box_test.c` on the host under ASan and UBSan, with the
box mapped below 4 GB (the calls return pointers in a `uint32_t`, as on the
target): init, alloc, free of interior/host/stack/duplicate pointers,
first-fit reuse, the table limit, realloc in place and moving, 20000 random
operations against an overlap and order check, the heap calls through the ext
hook. `make asm`: the stubs the host writes are byte for byte what the
assembler makes of `stubs_expected.S`. Four changes (a free that accepts an
interior pointer, first fit without the padding, the ecall number off by one,
`ret` through a1) are each caught. `umode_load.c` was parsed against
elf_loader 2.1.0's own headers with stand-ins for IDF's, which found a missing
include.

*Not checked:* an ESP-IDF link (that `--wrap` on an INTERFACE link option
reaches elf_loader's archive; the `elf_loader` component name with the
registry's `espressif/elf_loader`; `private/elf_types.h` being reachable); a
board; an ELF loaded.

**What this does not yet give Spurious.** A scan of its main/ for names in
`exports.txt` and the storage section finds about 75 it calls. None but the
heap is in a box table yet, and three kinds need more than a handler: libc's
pure functions (string, `snprintf`, `qsort` with its comparator) belong in
the app's ELF, not behind an ecall -- a host `qsort` would call the
comparator in M-mode; the stdio and FatFs calls pass handles (`FILE *`,
`FIL *`) whose contents the program could rewrite, so the host must hand out
numbers and keep the objects; and the board's init calls are the launcher's
and become no-ops. That is 0005 onward, with a sandbox build of the app.

### u-feckless-0005 -- `feckless_box_libc`: building an app for a box

The app's side. A boxed app's imports are `ecall`s, so pure libc goes in the
app's own ELF -- and `qsort` must: the host would run the comparator in
M-mode. `feckless_abi_box_elf()` is `feckless_abi_elf()` with that linked in.

**What the toolchain allows**, found by linking each name alone into a shared
object with `project_elf()`'s flags (riscv32-esp-elf 15.2.0,
`esp-15.2.0_20251204`, rv32imafc_zicsr_zifencei_zaamo_zalrsc/ilp32f, the
release fetched from GitHub):

- picolibc's `libc.a` is not built `-fPIC`. The string and memory functions,
  `qsort`, `bsearch`, ctype, `gmtime_r` and a few more link. `strtol`/`strtoul`/
  `atoi` do not (`R_RISCV_TPREL_HI20 against errno`: thread-local), nor
  `snprintf`/`vsnprintf`/`sscanf`/`strtod`/`strftime` (`R_RISCV_HI20` to
  their tables), nor `rand`, `abort`, `strerror`; `strdup` and
  `__assert_func` pull in picolibc's own `malloc` and locks.
- `libgcc.a`: 20 of v1's 39 helpers link with nothing undefined (listed in
  `libgcc_names.txt`); the other 19 reach `__clz_tab` absolutely
  (`__adddf3`, `__muldf3`, `__divdi3`, `__floatsidf` ...). They take and
  return values only -- no pointer, no callback -- so they stay imports and
  the host can answer them.
- `project_elf()` links with its own flags, not the project's, so `-lc`
  would be the default multilib's newlib (ilp32, against an ilp32f app), and
  `-print-file-name=libc.a` answers newlib's even with `--specs=picolibc.specs`.
  The macro finds picolibc's as the specs do:
  `$(-print-sysroot)/../picolibc/riscv32-esp-elf/lib/$(-print-multi-directory)/libc.a`.

**So:**

- `cmake/archive_subset.cmake` copies named members out of an archive --
  `picolibc_names.txt` from `libc.a`, `libgcc_names.txt` from `libgcc.a` --
  never the archive whole. `nm -A` prints `lib.a:member.o:00000000 T name`
  with no space after the member's colon; the first version expected one.
- `src/box_strto.c`: `strtol`, `strtoul`, `strtoll`, `strtoull`, `atoi`,
  `atol`, written for this (MIT), setting `errno` through `__errno()`.
  `src/box_errno.c`: the app's own `__errno()` (feckless_abi already compiles
  every component with `-D__PICOLIBC_ERRNO_FUNCTION=__errno`, 9017).
- `src/box_printf.c`: eyalroz/printf v6.4.0 (commit 92c7359, MIT, vendored
  unchanged in `vendor/printf`) under the standard names; `printf` goes a
  character at a time to the host's `putchar`. Its `%Lf` converts with
  `__trunctfdf2`, which is not a v1 name; abicheck refused the first link for
  it. A long double is passed by reference on this ABI, so a host call would
  read a pointer; it is linked from libgcc instead, where it is clean.
- `include/feckless_box.h`: `feckless_abi_require_box()`, a reference to
  `feckless_abi_box_v1`. `feckless_abi/sections/box.txt` declares that
  symbol and no names, so abicheck accepts it, and no component defines it:
  a trusted launcher refuses a boxed app by name, and a boxing one (which
  puts it in its call table as data) can tell one from the other.
- `cmake/boxcheck.cmake`, after abicheck: the ELF refers to
  `feckless_abi_box_v1`, and imports nothing in `inapp.txt`.

*Checked with the toolchain*, outside IDF: the three sources compile; the
subsets are 31 members of `libc.a` and 17 of `libgcc.a`; a test app using
`qsort` with a comparator, `strcasecmp`, `strtoul`, `snprintf` with `%f` and
`%lld`, `tolower`, `isalpha`, `errno`, `malloc` and `gfx_draw_text`, linked
with `project_elf()`'s link line, imports only `malloc`, `free`,
`gfx_draw_text`, the two version symbols and ten libgcc value helpers, and
every relocation naming a symbol names one of those; abicheck passes it
(`15 symbols, all in feckless_abi_v1 + feckless_abi_box_v1`) and boxcheck
passes it. Without `feckless_abi_require_box()`, boxcheck fails and deletes
the ELF; with `box_strto.c` left out, abicheck passes (`strtoul` is a v1 name)
and boxcheck fails naming `strtoul` and `atoi`. The first boxcheck run failed
for another reason -- `IN_LIST` needs policy CMP0057 in script mode -- and was
fixed before these. *On the host:* `strto*` against glibc, 801980
comparisons of value, end and errno, the same (an invalid base is unspecified
by C, and glibc leaves `*end` unset there, so `end` is compared for valid
bases only); four changes to it (overflow off by one, `0x` with no hex digit,
`LONG_MIN` refused, leading `0` not octal) each caught; the vendored printf
against glibc's for 16 format lines.

*Not checked:* the macro in an IDF build (`CMAKE_C_FLAGS` carrying
`-march`/`-mabi` at that point, the generated archives' dependencies,
`esp-idf/feckless_box_libc/libfeckless_box_libc.a` as the path), any of it on
a board, and an app's ELF loaded into a box. No launcher serves a boxed app's
imports yet; the libgcc value helpers, stdio and the rest are the host's table
(0006).

### u-feckless-0006 -- the host's call table, and an eighth argument

`feckless_box_calls`, a new component a launcher links: the table
`feckless_umode_load()` takes, for what Spurious's ELF calls outside storage.
Its imports were read from its main/ (its ELF build: main.c, stardict.c,
sd_io_fatfs.c, dmeta.c, with tinfl and feckless_keyboard linked in) --
`usbhost_*` and `esp_log_level_set` are its standalone build's only, and
feckless_keyboard takes only `gfx_draw_text`, `gfx_fill_rect`, `gfx_text_w`.

- **The stub changes** (feckless_umode, 0004): `gfx_draw_para` has eight
  integer arguments, the eighth in a7, which the stub overwrote with the call
  number. Each stub now starts `mv t0, a7` (t0 is caller-saved, so a function
  may clobber it), 16 bytes a stub; `feckless_umode_arg(w, 7)` reads t0, and
  from the ninth on the program's stack, range-checked.
  `feckless_umode_ret64()` sets a1 for a 64-bit result; the host loop writes
  only a0, so a handler's a1 stands.
- **libgcc**: the 15 helpers 0005 found cannot link into an app and pass only
  integer registers. A double and an int64 are a pair of registers, low word
  first, on ilp32f. Division by zero and `INT64_MIN / -1` give RISC-V's
  answers instead of C's undefined ones. The five that pass a float in fa0 are
  left out: the trap saves no FP register, and whatever the host runs before
  the handler may change fa0.
- **The log**: IDF 6.1's `esp_log(esp_log_config_t, tag, fmt, ...)` is what
  `ESP_LOGx` calls; the config is a one-word struct, passed in a0 as a
  `uint32_t` is (checked: `ESP_LOG_CONFIG_INIT(INFO)` with formatting is
  `li a0,19` with riscv32-esp-elf 15.2.0). `feckless_box_libc` now has
  `esp_log`, `esp_log_va`, `esp_log_write` and `esp_log_writev`: they format
  the line with its vsnprintf and call `feckless_box_log(kind, cfg, tag, msg)`,
  a name in the box section (`sections/box.txt`), so abicheck takes it. The
  host copies both strings (tag to 64 bytes, message cut at 512) and calls
  its own `esp_log`/`esp_log_write` with `"%s"`.
- **The board**: the app's init calls go to the real ones, which the libraries
  allow again (feckless_abi's README); the panel and the I2C bus are numbers
  in the app (`lcd_init` writes one, `gfx_init`/`touch_init` take only that
  number). `touch_get`, `gfx_wrap_line`, `time` and `gettimeofday` check
  their out-pointers before writing; the gfx calls check their strings
  (to 64 KB).

*Checked:* `test/box_calls_test.c` on the host under ASan and UBSan, through
feckless_umode's ext hook with a box mapped below 4 GB, against recording
stand-ins for gfx, lcd, touch, tab5io, the timer and the log: every call's
result and what reached the board, every refusal (host pointers, unterminated
strings, wrong tokens, a long tag), the eighth argument through t0, 64-bit
results through a1. Four changes are caught (a missing out-pointer check --
the first version of that mutation did not compile and so tested nothing --
the colour read from a6, C's division by zero, the host's panel pointer handed
out). feckless_umode's tests pass with the new stub, and the stubs are still
the assembler's bytes.

*Not checked:* `box_calls.c` against the real headers in an IDF build (its
`#include`s are the libraries' own names: `gfx.h`, `lcd.h`, `touch.h`,
`tab5io.h`); a board.

### u-feckless-0007 -- storage for a boxed app

`src/box_storage.c` in `feckless_box_calls`: what Spurious's ELF calls to
read its dictionaries -- sd_io_fatfs.c's FatFs with fast seek, stardict.c's
`fopen`/`fgets`/`fread`/`fseek`/`ftell`, main.c's `opendir`/`readdir` and
the storage handler -- added to `feckless_box_calls_v1()`, with
`feckless_abi_storage_v2` as data.

- **FatFs**: an app's `FIL` holds `obj.fs` (the volume's `FATFS`) and
  `cltbl`, both pointers FatFs follows; an app that rewrote them could aim
  FatFs at anything. So the real `FIL` is the host's (8 open at once), keyed
  by the address of the app's, which the app allocates and passes to every
  call. After each call `obj.objsize`, `fptr`, `flag` and `err` are copied
  into the app's -- what `f_size`, `f_tell`, `f_eof` and `f_error` read
  (IDF 6.1's `ff.h`, fetched to check) -- and nothing else.
- **Fast seek**: the app sets `cltbl` to its own table and calls
  `f_lseek(fp, CREATE_LINKMAP)`, reading the first word back (used, or
  needed with `FR_NOT_ENOUGH_CORE`). The host reads that count (at most 16384
  items, the table checked to fit the box), builds a table of its own, hands
  FatFs that one, and writes back only the first word. Later seeks and reads
  use the host's table while the app's `cltbl` still names the table it was
  built for; clearing or changing `cltbl` turns it off.
- `f_lseek`'s 64-bit offset arrives in a1 (low) and a2 (high): riscv32-esp-elf
  15.2.0 puts a `uint64_t` second argument there with no pair alignment
  (`mv a2,a1; li a1,5`).
- **stdio and directories**: a number for each `FILE` (8) and `DIR` (4);
  `readdir()` copies the `struct dirent` into a buffer in the box that the
  slot keeps; `storage_mount_path()` copies its string into the box. If the
  app frees one of those buffers it is allocated again.
- **The lease and the hold**: `storage_io_release()` releases only what the
  app acquired; `feckless_box_calls_end()` closes every file and directory,
  releases the app's remaining leases and its `storage_hold()`. The launcher
  calls it after `feckless_umode_unload()`.

*Checked:* `test/box_storage_test.c` on the host under ASan and UBSan,
playing Spurious's own sequences (`sd_file_open` with its 256-item table
refused and the 300 asked for, `sd_file_read` with a seek past 4 GiB, the
.ifo by `fgets`, a whole file by `fseek`/`ftell`/`fread`, the dictionary scan
with `readdir`'s `d_name` and `storage_join_path`) against a stand-in FatFs
and storage handler over real files and the host's stdio and dirent, and the
end with everything left open. Seven changes are each caught: the host's
`FATFS` pointer copied back, FatFs handed the app's table, the high word of
the offset dropped, `end` forgetting the lease, a release past the app's own
acquires, `readdir` returning the host's dirent, `fread` without its
overflow check -- that one only after the test was made to rewind and keep a
canary after a 16-byte buffer; the first version read at end of file and
passed it. 0006's test now counts three data entries.

*Not checked:* the real FatFs, storage handler and VFS in an IDF build; a
board. Not served yet: writes, `f_stat`, `f_opendir`/`f_readdir`, POSIX
`open`/`read`/`access`, `fseeko`/`ftello`, the storage list and the rest of
the storage section.

### u-feckless-0008 -- an app that gives up ends; the log level

A comparison of Spurious's sources (main/, tinfl, feckless_keyboard) against
`inapp.txt` and the table found one real gap: `ESP_ERROR_CHECK()`, three
times in its app_main, imports `_esp_error_check_failed`, which no box
served, so its load would have failed on that name. (`access`, `open`,
`read`, `write`, `log` and `fseeko` matched only words in comments;
`esp_app_get_description` is linked into the app by `feckless_abi_elf()`.)

- `_esp_error_check_failed`, `abort` and `__assert_func` log what failed --
  the code, file, line, function and expression, each string checked and
  copied, "?" for one that is not the app's -- and end the app
  (`FECKLESS_UMODE_END_KILLED`). The launcher goes on.
- `esp_log_level_get` and `esp_log_level_set` for the app's tags; `"*"` is
  refused, being every tag's default.

*Checked:* in `test/box_calls_test.c`, each ends the window, with what it
logged, and the level calls with their refusals. 73 calls. Not built with
ESP-IDF.

### u-feckless-0009 -- the new components at the branch's version

The `umode` branch was made from `ff85788`, the commit before v0.10.3's
"Bump version to 0.10.3", so its components say `version: "0.10.2"`; the
three this branch added (`feckless_umode` 0002, `feckless_box_libc` 0005,
`feckless_box_calls` 0006) were written at 0.10.3, and the "One version"
check in `test.yml` fails on two versions. They are 0.10.2 now, as the
branch is. Nothing else changes; the code at `ff85788` is v0.10.3's but for
those lines.

*Checked:* `grep -h '^version:' components/*/idf_component.yml | sort -u` is
one line, `version: "0.10.2"`. The tag workflow sets every component at once
when the branch is tagged or merged.

### u-feckless-0010 -- IDF 6.1's stack-guard macro takes its registers

The first ESP-IDF build (Avoidant's umode branch, IDF 6.1) stopped in
`umode.S`, at both hand-overs of the stack guard:

    umode.S:83: Error: illegal operands `sw ,(((0x3FF00000+0x6000)+0xb8)-(0x3FF00000+0x6000))(t0)'

IDF 6.1's `ESP_HW_STACK_GUARD_SET_BOUNDS_CUR_CORE` is `reg1 sp_min sp_max`;
IDF 5.5.4's, which the protected-mode sample was written against, took
`reg1` alone and stored a0 and a1. Called with `t0` only, `\sp_min` and
`\sp_max` were empty. Both calls now name them -- `t0 a0 a1`, where the code
already put the bounds -- so the instructions are what 5.5 assembled. The
`MONITOR_START`/`STOP` macros are unchanged between the two.

**Why `make asm` did not catch it:** its stand-in for
`esp_private/hw_stack_guard.h` (0002) made every guard macro a `nop`, so any
arguments assembled. The stand-in is now IDF 6.1's own macros, copied from
`components/esp_system/port/include/private/esp_private/hw_stack_guard.h`
(Apache-2.0, Espressif's notice kept), with the ESP32-P4's register addresses
from IDF 6.1's `assist_debug_reg.h`, `reg_base.h` and `assist_debug_ll.h`
(base 0x3FF06000, spill bits 0x300). `make compare` rewrites the sample's
5.5-style call to the 6.1 form in a copy before assembling it, and the guard
path is now compared through the real macro bodies, not nops.

Also from reading IDF 6.1's headers for the files the build had not reached:
`ETS_INVALID_INUM` is in `soc/soc.h`, which `umode_idf.c` did not include and
none of its includes bring in; it is included now. `esp_rom_route_intr_matrix()`,
`ETS_ASSIST_DEBUG_INTR_SOURCE`, `esp_ipc_call_blocking()`,
`esp_cpu_get_core_id()` and `portSET_INTERRUPT_MASK_FROM_ISR()` are where
and as the code uses them.

*Checked:* with the new stand-in, the old `umode.S` gives the build's error
(`illegal operands 'sw ,((0x3FF06000+0xb8)-0x3FF06000)(t0)'`) from the IDF
toolchain's GNU as (riscv32-esp-elf 15.2.0); the new one assembles with it,
guard on and off, and with clang (`make asm`); `make compare`: the same
instructions as the sample, guard on and off; the host tests pass.
*Not checked:* the rest of the IDF build past `umode.S`.

### u-feckless-0011 -- what the PMP read back, and its granularity

*On a Tab5* (ESP32-P4 v1.3, IDF v6.1-829-g9a97f6c54ec), Spurious's
standalone .bin of u-spurious-0001: the card mounted, esp_elf relocated the
reader into the box (`ELF: elf->entry=0x48005fe0`), and then

    E feckless_umode: PMP read back differently on cores 0x3: an entry is locked
      (CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE must be off) or the granularity
      is coarser than 4 bytes
    E standalone: the reader would not load in a box: ESP_ERR_INVALID_STATE

on both cores. `grep REGION_PROTECTION sdkconfig` there:
`# CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE is not set`. So the more likely
cause is the granularity -- the box's end, `base + size`, rounded by the
hardware -- which the sample never showed: its ranges were IRAM's and a
static pool's, aligned by the linker. This patch makes the next run say
which, instead of guessing again:

- **Before** programming, each core's sixteen entries are read; any already
  locked is logged with its cfg and address.
- **The granularity** is measured as the privileged spec gives it: with entry
  15 off (and not locked), all ones into `pmpaddr15`, read back; the bits
  below G read as zero and the granule is `2^(G+2)` bytes. Logged at INFO on
  every apply (`core N: PMP granularity B bytes`), and with the raw value on a
  mismatch.
- **On a mismatch**, each entry that differs is logged as written and as read
  (cfg and address), per core, with whether the build had
  `CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE` on.
- **The box** (`feckless_umode_load()`) is now 4 KB-aligned at both ends --
  `heap_caps_aligned_alloc(4096, ...)` and the size rounded down to 4 KB --
  where it was 64 bytes. A precaution for any granularity up to 4 KB; the
  log above will say whether it was the cause.
- Building with the IDF toolchain's gcc found one more thing, from 0002 (and
  the sample): the static assert on the CLIC mask shifted `0xFF << 24` as an
  `int`, an overflow compared with an unsigned constant (`-Wsign-compare`
  under `-Werror`). It shifts a `uint32_t` now.

*Checked:* every `feckless_umode` source parses with riscv32-esp-elf-gcc
15.2.0 at `-Wall -Wextra -Werror` against stand-in headers (IDF's log macros
there discard their arguments, which is why `granule()` is marked unused: IDF's
can, with logging compiled out); the granule arithmetic for 0xffffffff,
0xfffffffe, 0xffffffc0, 0xfffffc00 (4, 8, 256, 4096 bytes); the host tests and
`make asm`. *Not on a Tab5 yet.*

*What to send back from the next run:* the `feckless_umode: core N: PMP
granularity` lines, and if it still fails, every `feckless_umode: core N:
entry ...` line.

### u-feckless-0012 -- locked entries are the bootloader's

*0011 on a Tab5* (Spurious's standalone .bin, ESP32-P4 v1.3, IDF
v6.1-829-g9a97f6c54ec): `core 0: PMP granularity 0 bytes ... -- not probed,
entry 15 locked`, and on both cores eight entries locked before this firmware
wrote any:

    entry  0 was locked before: cfg 0x9b addr 0x09ffffff   NAPOT RW  0x20000000-0x30000000
    entry  1 was locked before: cfg 0x9b addr 0x0ffc3fff   NAPOT RW  0x3ff00000-0x3ff20000
    entry  2 was locked before: cfg 0x9d addr 0x13f03fff   NAPOT RX  0x4fc00000-0x4fc20000 (ROM)
    entry  3 was locked before: cfg 0x80 addr 0x13fc0000   OFF, the TOR base 0x4ff00000
    entry  4 was locked before: cfg 0x8f addr 0x13ff0000   TOR RWX   to 0x4ffc0000 (HP SRAM)
    entry  6 was locked before: cfg 0x9d addr 0x107fffff   NAPOT RX  0x40000000-0x44000000 (flash)
    entry 11 was locked before: cfg 0x9f addr 0x14042fff   NAPOT RWX 0x50100000-0x50108000 (LP RAM)
    entry 15 was locked before: cfg 0x9b addr 0x1401ffff   NAPOT RW  0x50000000-0x50100000

That is IDF 6.1's `esp_cpu_configure_region_protection_rev_less_than_v3()`
(`esp_hw_support/port/esp32p4/cpu_region_protect.c`, non-MEMPROT branch),
entry for entry -- so not granularity, and not the ROM. Its one caller is
`bootloader_init_mem()`, under `CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE`,
in the second-stage bootloader and in the app's `cpu_start.c`. The app's
`sdkconfig` had the option off; the bootloader's compile time,
`Nov 8 2026 16:57:03`, was the same in both runs while the app changed. So the
bootloader in the flash was built with it on, and its locks hold into the app.

The error now says so when any entry was locked before this firmware set one,
and points at `build/bootloader/config/sdkconfig.h` and at flashing the
bootloader (`idf.py flash` or `bootloader-flash`; `app-flash` keeps the old
one). With nothing locked, a mismatch is the granularity, as before.

*Checked:* `umode_pmp.c` parses with riscv32-esp-elf-gcc 15.2.0 at `-Wall
-Wextra -Werror`. Not on a Tab5. The granularity is still unmeasured: the
next run with a rebuilt bootloader logs it.

### u-feckless-0013 -- ESP-IDF's app region protection, not run

0012 blamed the bootloader. It was not: the Tab5's bootloader was built with
the option off (`build/bootloader/config/sdkconfig.h` has no
`CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE`, and the one in the flash is that
build, `Nov 8 2026 16:57:03`). The lock bits say who wrote the entries:
`cpu_region_protect.c` writes entries 3, 4, 6 and 11 with `CONDITIONAL_*`
permissions, which in a bootloader build have no L bit and in an app build
do. 0011 read them locked (0x80, 0x8f, 0x9d, 0x9f). The app wrote them.

**Why:** ESP-IDF 939043ea83 (release/v6.1, 2026-08-06), "do not gate
application region protection on bootloader config". `bootloader_mem.c` is
now `#if !BOOTLOADER_BUILD || CONFIG_BOOTLOADER_REGION_PROTECTION_ENABLE`: the
app always runs `esp_cpu_configure_region_protection()`. The Tab5's IDF,
v6.1-829-g9a97f6c54ec, has it; the v6.1 tag, which 0001-0011 were read
against, and IDF 5.5.4, which the sample was, do not. No configuration turns
it off in the app any more.

Living with its layout is no box: it gives user mode read and write over
internal SRAM (entry 4, 0x4ff00000-0x4ffc0000: the host's stacks, task
control blocks, a window's saved registers) and over the CPU's and the LP
peripherals (entries 0, 1, 15), all locked.

**So:** `src/umode_wrap.c`, and `-Wl,--wrap=esp_cpu_configure_region_protection`
on the component's link, as 0004 wraps `esp_elf_malloc`. The app's call is a
no-op that counts itself (in IRAM; the count in .data from a non-zero start,
so a later .bss clear does not hide it); the PMP stays in its reset state, as
the v6.1 tag left it. `feckless_umode_idf_region_protection_skipped()` gives
the count, and every apply logs it (`ESP-IDF's region protection skipped N
times at start-up`, one per core). Entries locked with a count of 0 is the
wrap missing from the link, and the error says so; locked with the count
right is the bootloader, as 0012 says. Lost, for an app that links this
component: what IDF's call adds -- M-mode faults on unmapped gaps and on 0x0,
and W^X for IRAM -- which the v6.1 tag did not add either with the option
off. The bootloader is a build of its own and still needs the option off:
it locks entries 0, 1, 2 and 15 whatever `CONDITIONAL_*` says.

Also, from the Tab5's sdkconfig: `CONFIG_SOC_CPU_PMP_REGION_GRANULARITY 128`.
`feckless_umode_pmp_apply()` now refuses a grant whose ends are not on
`SOC_CPU_PMP_REGION_GRANULARITY`; the box, 4 KB-aligned since 0011, is.
`feckless_umode_pmp_plan()`, which has no ESP-IDF, still checks 4 bytes.

*Checked:* in IDF at 9a97f6c54ec, P4 has one definition of
`esp_cpu_configure_region_protection()` (`port/esp32p4/cpu_region_protect.c`)
and one caller (`bootloader_mem.c`), in another component's archive. The wrap
on that shape, with riscv32-esp-elf 15.2.0: a caller in one archive, the
definition in another, `umode_wrap.o` in a third -- without the wrap
`bootloader_init_mem` jumps to `esp_cpu_configure_region_protection`, with it
to `__wrap_esp_cpu_configure_region_protection`, and IDF's is not linked.
`umode_pmp.c`, `umode_wrap.c`, `umode_load.c`, `umode_idf.c` parse at `-Wall
-Wextra -Werror`. *Not on a Tab5.*

*What to look for:* `feckless_umode: ESP-IDF's region protection skipped 2
times at start-up`, `core 0: PMP granularity 128 bytes`, no `locked before`
lines, and the reader in its box.

### u-feckless-0014 -- a box's ELF is resolved against the box alone

*0013 on a Tab5* (Spurious's standalone .bin, ESP32-P4 v1.3, IDF
v6.1-829-g9a97f6c54ec) -- **the first app in a box**:

    feckless_umode: core 0: PMP granularity 128 bytes
    feckless_umode: core 1: PMP granularity 128 bytes
    feckless_umode: ESP-IDF's region protection skipped 2 times at start-up
    feckless_umode: app in its box at 0x48003000, 24576 KB, 73 calls; 60 KB used by the load
    standalone: the reader in a box of 24576 KB
    spurious: === Spurious v0.1.0-pre1-12-gf273f56-dirty, built ... ===
    tab5_lcd: ST7121 initialised (720x1280)
    ST7123: Touch panel create success, version: 1.0.2

The wrap worked (two calls skipped, nothing locked); the granularity is 128
bytes, as `SOC_CPU_PMP_REGION_GRANULARITY` says; the reader's constructors and
app_main ran in user mode; its banner came through the box's log line, its
panel and touch through the box's board calls. Thirty seconds on, the card was
swapped, and on the remount:

    standalone: the reader ended: reason 1, instruction access fault at 0x4ff09c62
    --- 0x4ff09c62: calloc at esp_libc/src/heap.c:39

The reader had jumped to IDF's own `calloc`, in internal RAM; the PMP stopped
the fetch and the window ended with FECKLESS_UMODE_END_FAULT -- the box doing
what it is for. But the import should have been the box's stub.

**Why:** elf_loader 2.1.0's `elf_find_sym()` calls a resolver whose default,
`elf_find_sym_default()`, searches elf_loader's own tables first -- with
`CONFIG_ELF_LOADER_LIBC_SYMBOLS` (default y) `malloc`, `calloc`, `realloc`,
`free`, `puts`, `putchar`, `printf`, `__divdf3`, `__ltdf2`, `__gtdf2`,
`__floatunsidf`, `__fixunsdfsi` and the rest, with `CONFIG_ELF_LOADER_ESPIDF_SYMBOLS`
lwIP's socket calls -- as the host's functions, and the tables registered with
`esp_elf_register_symbol()` only after. 0004's registered table lost to them.
The first card evidently opened no dictionary, so `calloc` on the remount was
the first of them to run.

**So:** while a box is relocated, `elf_set_symbol_resolver()` (elf_loader's
own hook, `private/elf_symbol.h`) installs `box_resolve()`, which answers from
the box's table and nothing else; `elf_reset_symbol_resolver()` puts the
default back after. Every import resolves to a stub or a data copy in the box,
or to nothing, and then esp_elf fails the load naming it (`Can't find common
<name>`), which is the point: a name the box does not answer must not
quietly reach the host. The box's table is no longer registered with
`esp_elf_register_symbol()` at all -- with the resolver it is not needed, and
registered it was visible to anything else loaded meanwhile. Relocation looks
names up in exactly two places, both through `elf_find_sym()`.

*Checked:* `umode_load.c` parses with riscv32-esp-elf-gcc 15.2.0 at `-Wall
-Wextra -Werror` against elf_loader 2.1.0's own headers. *Not on a Tab5.*

*What to look for:* the reader through a card swap, a dictionary opened and a
word looked up; or, if the load now fails, `ELF: Can't find common <name>`,
which is a name the box's table lacks (feckless_box_calls).

### u-feckless-0015 -- reads into a box go through internal RAM

*0014 on a Tab5* -- **Spurious in its box, end to end**: banner, panel and
touch as before; the card swapped; then, all through the box's calls,

    tab5_storage: microSD mounted at /sd
    sd_io: 0:/dict/wiktionary_en-simple_all_nopic_2026-10/...dict.dz: fast seek, 4 of 256 table items
    spurious: wiktionary_en-simple_all_nopic_2026-10: 54189 words, 475 synonyms (out of order: sorted), opened in 910 ms

-- the dictionary scan (`opendir`/`readdir`, `storage_join_path`), the .ifo by
`fgets`, the .idx by `fread`, the .dict.dz through FatFs with the box's
mirrored fast-seek table (0007), and the sort in the app's own `qsort`. The
reader's imports, read from its ELF (`readelf -s`), were 59, every one in the
box's table and none an in-app name.

And one thing seen: the panel went cyan for a moment while the dictionary
loaded. That is the DSI underrun feckless_graphics_handler's lcd.c and
feckless_storage_handler's storage_io.c describe: the panel scans out of
PSRAM and cannot wait, and a large read whose DMA lands in PSRAM makes the
card a second bus master there -- "the cyan follows reads, not draws". The box
is in PSRAM, and 0007 handed the app's buffer straight to `fread()` and
`f_read()`: the whole .idx in one `fread`, the .dict.dz in 16 KB `f_read`s.

**So:** both now read through one internal, DMA-capable staging buffer in
8 KB slices (`READ_SLICE`, storage_io's `PLAYBACK_SLICE`) and copy into the box
with the CPU. A short slice or an error ends the read, as one call would have;
`fread` returns whole items; the bytes and errors are what the unsliced call
gave. If the buffer cannot be allocated, reads go direct as before. A boxed
app's reads are then better behaved than a trusted app's, whose large reads
still DMA into PSRAM.

*Checked:* `test/box_storage_test.c`: a 19000-byte `f_read` across two slice
edges lands byte for byte and is three FatFs reads; a read past the end
stops short; the stand-in FatFs records that no `f_read` was given a
destination in the box; `fread` of 20000 bytes byte for byte, and 3-byte
items over 20000 bytes give 6666 with the file at its end. Two changes are
each caught (FatFs handed the box again; `fread` counting bytes).
`box_storage.c` parses with riscv32-esp-elf-gcc 15.2.0 and picolibc's headers
at `-Wall -Wextra -Werror`. *Not on a Tab5.* What to look for: the same
dictionary opening with no cyan, and the "opened in" time about the same.

### u-feckless-0016 -- windows are interruptible

*0015 on a Tab5*: Spurious in its box, the same dictionary -- still a blue
flash, between its "opening" screen and the word list. So not the reads.

**The cause** is the window, as 0001 warned ("a long computation between
syscalls delays the tick on its core"). The sample's `umode_enter` raised the
CLIC threshold to its maximum, so no interrupt reached a window; and IDF's
DPI driver restarts the framebuffer DMA from an interrupt at the end of every
frame (IDF at 9a97f6c54ec, `esp_lcd/dsi/esp_lcd_panel_dpi.c`,
`mipi_dsi_dma_trans_done_cb` -> `dw_gdma_channel_enable_ctrl()`), on the core
that called `lcd_init()` -- the host task's, the window's. Spurious opening a
dictionary runs `qsort` over 54189 words (`out of order: sorted`) in its own
code, with no call to the host: one long window, the frame interrupt held off,
the DSI bridge starved, the panel blue until the sort is done.

**Why the sample masked:** an interrupt taken in U-mode enters the private
vector, which does not service it, and an edge-triggered source has its
pending bit cleared on hardware-vectored entry -- lost. On this target every
CLIC line is hardware-vectored (IDF's `cpu_start.c`: `esprv_int_set_vectored(i,
true)` for all 32). A level-triggered source is not lost: it stays asserted,
and the trap path puts IDF's vectors back before the `mret` that restores
MIE, so IDF takes it at once. Outside IDF's tests and other chips' ports
nothing in IDF passes `ESP_INTR_FLAG_EDGE`.

**So:**

- `feckless_umode_enter` no longer raises the threshold (it still saves it, and
  the trap restores the same value). An interrupt in U-mode is a trap like
  any other; the host loop counts it and re-enters (0003). When the trap's
  `mret` brings MIE back, IDF's handler runs -- and FreeRTOS may switch the
  host task out there, so a window is now preemptible, not cooperative.
- The trap entry re-pends an edge-triggered interrupt: for an interrupt cause,
  it reads the line's CLIC control word (`0x20801000 + 4 * id`, core-local),
  and if bit 17 (the trigger's edge bit) is set, writes 1 to its pending byte.
  `umode_pmp.c` asserts those against IDF's `clic_reg.h` (`CLIC_INT_CTRL_REG`,
  `CLIC_INT_ATTR_TRIG_S == 17`, `CLIC_INT_IP == 1`).
- `make compare` checks the CSR reads and `pmp_program` against the sample;
  `umode_enter` and the trap entry now differ from it on purpose. Its
  normalisation stripped space-indented offsets only and objdump indents
  relocation lines with tabs, so code moving was reported as different; it
  strips both now (and a changed `csrr` in `read_pmpcfg` is still caught).

*Checked:* `umode.S` assembles with the IDF toolchain's GNU as and with clang,
guard on and off, against IDF 6.1's own stack-guard macros; the static asserts
compile against the CLIC layout taken from IDF's `clic_reg.h`; the host tests
pass. *Not on a Tab5.*

*What to look for:* the dictionary opening with no blue flash; the reader's
`ended` line showing a large interrupt count (every tick on its core now lands
in a window); nothing else changed. If the board hangs or panics in an
interrupt handler while a box runs, that is an interrupt this reasoning did not
cover: send the panic's `MCAUSE` and backtrace.

### u-feckless-0017 -- windows are masked again; preemption is opt-in

0016 made things worse. Spurious standalone panicked within a second of
start-up, and again during a dictionary load:

```
Guru Meditation Error: Core  0 panic'ed (Interrupt wdt timeout on CPU0).
MEPC    : 0x4ff02b84  RA      : 0x48007f0a
--- 0x4ff02b84: feckless_umode_trap_entry at umode.S:724   (.Lkresume)
T0      : 0x00011880  T1      : 0x00010088
```

The exit path was doing what it should. T1 is the kernel's saved
mstatus, and it has MIE set. T0 is the mstatus the exit wrote, with
MPP=M and MPIE=1. The watchdog's own interrupt was taken on the first
instruction back in M-mode. So interrupts were reaching ESP-IDF at
`.Lkresume`, yet CPU0's tick had not fed the watchdog for the whole
timeout.

Our best reading is that the tick was lost, not delayed. Every line is
hardware-vectored. If an edge-configured source is claimed by the
private vector and the re-pend write does not take, the ISR never runs.
The source's status is then never cleared, so it never makes another
edge. This has not been confirmed on silicon.

Until it is, `umode_enter` again raises the CLIC threshold to its
maximum, as the sample and 0015 did. The 0016 path, with the threshold
left alone and the edge re-pend, now sits behind
`CONFIG_FECKLESS_UMODE_PREEMPTIBLE`, a new Kconfig option that defaults
to off. The blue flash while a dictionary loads comes back with this:
the panel is starved for as long as the box computes without a syscall.

### u-feckless-0018 -- SD_HOST's per-init INFO line is quiet

On IDF 6.1 the SD host driver logs `I SD_HOST: src_freq_hz: 160000000`
every time the host is initialised. The storage poll initialises it once
a second until a card mounts. One Spurious boot printed 58 of those lines
before the card answered. `sd_mount_at()` now lowers the `SD_HOST` tag to
WARN, unless something has already set it lower. The driver's warnings
and errors still show. Network's temporary `ESP_LOG_NONE` during
`esp_hosted_deinit()` saves and restores the level, so the two don't
conflict.

### u-feckless-0019 -- the mount poll is silent

Under Avoidant (log of 2026-11-09), pulling the card made every 1 Hz
mount attempt print five lines: `sdmmc_init_ocr: send_op_cond (1)
returned 0x107`, two `sdmmc_card_init` / `sdcard_init failed`, and two
HINTs telling the user to reboot. That is the poll's normal state with no
card, not a fault. `sd_mount_at()` with `verbose == false`, the poll's
call, now sets `sdmmc_common`, `sdmmc_sd`, `sdmmc_cmd`, `vfs_fat_sdmmc`,
`vfs_fat` and `SD_HOST` to NONE around `esp_vfs_fat_sdmmc_mount()` and
restores each saved level afterwards. The boot mount (`verbose == true`)
still shows everything. The storage handler's own messages are
unaffected, including the drop-to-a-slower-clock warning.

### u-feckless-0020 -- maths and heap_caps in a box

The next boxed app is Lothesome, the audio analyzer. It calls `powf`,
`cosf`, `atan2f`, `sqrtf` and `fmaxf`, and esp-dsp's FFT set-up uses the
trig. picolibc has these in its `libc.a`, but most were not compiled
position-independent. Linked with `-shared`, `atan2f`, `expf`, `exp2f`,
`fmodf`, `logf`, `log10f`, `log2f`, `powf`, the sin/cos range reduction
(`__rem_pio2f`) and `scalbnf` all fail with
`relocation R_RISCV_HI20 against a local symbol`. Building them from
source would mean bringing picolibc's maths build along too.

So `feckless_box_libc` gets its own, `src/box_math.c`, compiled with the
app:
- expf, exp2f, exp10f: range reduction by ln 2 split in two parts, then
  a degree-7 polynomial.
- logf: fdlibm's atanh series on [0.707, 1.414). log2f and log10f are
  logf scaled.
- sinf, cosf, tanf: k·π/2 subtracted using π/2 in nine 8-bit pieces.
  For k < 2^16 each product is exact, so a float near a multiple of π/2
  keeps its precision. Above |x| = 65536 the argument is first taken
  mod a float 2π, so the phase is only approximate.
- atanf: reduced to [0, tan π/12], then a series. atan2f, asinf and
  acosf are built on it.
- powf: exp2 of y·log2 x, with y·e split so that it doesn't round.
  Bases 10 and 2 go to exp10f and exp2f.
- fmodf: exact.
- The rounding functions, fmax/fmin and copysign: bit operations.
- sqrtf: `fsqrt.s`.

Compiled with `-fPIC` for the P4, `box_math.o` has no undefined
symbols, and with `box_heap.o` it links into a shared object at both -O2
and -Os.

`test/math_test.c` compares each function with the host's libm over
400 000 random arguments. Worst errors seen: expf 1.2 ulp, exp10f 1.4,
logf 1.3, log10f 2.2, sinf/cosf 3.1 up to 60 000 and 1.9 at the floats
nearest k·π/2, tanf 3.0, atan2f 2.6, tanhf 2.5, powf 6.5 for
x ≤ 100, |y| ≤ 8, and 10^y 1.3. sqrtf and the rounding functions are
exact. The test also checks the special values from C99 Annex F. powf's
error grows with |y·log2 x|, because float has no wider type for the
logarithm.

`src/box_heap.c` adds `heap_caps_malloc`, `_calloc`, `_realloc` and
`_free` as the box's own `malloc` family. The caps are ignored: a box
has one heap, and a host call that does DMA copies through its own
staging buffer. `heap_caps_aligned_alloc` is left out, because the
box's `free` would not know the offset. All of these names are in
`inapp.txt`, so a boxed ELF that imports any of them fails the build.

### u-feckless-0021 -- audio, USB and the font in a box

This is step 3 of the plan for running Lothesome in a box. Step 5, the
maths, and step 4's heap went in with 0020.

`feckless_box_calls` gets a new file, `src/box_audio.c`, with:
- `audio_out_init`, `_set_volume`, `_headphones`, `_capture_begin`,
  `_capture_read`, `_capture_end` and `_monitor_write`;
- `usbhost_init` and `_start`;
- twelve `uac_*` calls, covering streaming out and the USB microphone.

`box_calls.c` adds `tab5io_exp1`/`exp2`, `touch_present` and
`touch_set_rotation`. That brings the table to 104 entries.

The handles work like the panel and the bus. The app gets a number for
each expander, and `audio_out_init()` and `usbhost_init()` accept only
the right one. Each buffer is checked over its whole length before a
driver touches it, with the multiplication checked for overflow:
- a capture read: `max_frames * 2` int32, the size `audio_out.h`
  requires whichever source is running;
- a microphone read: `max_frames` times the channels the open reported
  (0 if no microphone is open);
- a monitor write: `frames * 2` int16;
- `uac_write`: `len` bytes.

The drivers copy with the CPU into and out of their own DMA buffers, so
box memory is never a DMA target. A read or write waits at most 2 s;
the app's task is blocked in the host call meanwhile. `uac_product()`
and `uac_mic_product()` copy their string into a buffer in the box, one
buffer each, so one call does not overwrite the other's result. Each is
capped at 127 characters. `uac_mic_open_bits` reads its in/out
arguments once and writes them once, through locals.
`feckless_box_calls_end()` closes a microphone the app left open, and
stops a stream or capture it started.

The font: `ark12.h`'s `ark12_glyph()` is inline and reads the tables in
place, so a boxed app that draws its own text needs them in the box. The
six tables are now data entries in the table. `ark12_lit` is declared
without a size, so `ark12.h` gets `ARK12_LIT_BYTES` (266488), and
`tools/gen_ark12.py` now writes that define too.

At about 380 KB the tables were too big to copy into every box, which
is what a data entry used to cost. So `feckless_umode`'s resolver now
copies a data entry the first time the ELF imports it, allocating from
the box as the relocation's own allocations do, and no longer at load.
Spurious imports none of them, so its box doesn't grow.

`heap_caps_malloc` stays in `feckless_umode`'s heap calls for apps
built before 0020. An app built now defines it itself, and
`inapp.txt` stops it from importing it.

Host tests: `box_calls_test` checks every new call against recording
stand-ins (`test/fake_audio.c`; fake `audio_out.h`, `uac.h`,
`usbhost.h` and `ark12.h`). That covers the token checks, buffers
running off the end of the box, a multiplication that overflows, host
addresses, the timeout cap, the two product buffers, and teardown
running exactly once. Two mutations were each caught: dropping the
overflow guard, and dropping the stop of the capture at the end.
`feckless_umode`'s tests pass. The lazy copy in `umode_load.c` runs
only under ESP-IDF, so it is not host-tested.

### u-feckless-0022 -- the framebuffer, granted beside the box

This is step 2 of the plan for running Lothesome in a box. Lothesome
draws its spectrum straight into `gfx_fb()`, sizing it with
`gfx_w()`/`gfx_h()`, then calls `gfx_blit()`. The framebuffer is the
host's 1.8 MB of PSRAM, outside the box. Copying it through a host call
every frame would cost more than the analysis does, so the app is given
the range itself.

`feckless_umode` gains two functions:
- `feckless_umode_app_grant(app, lo, hi, perm)` adds a PMP grant beside
  the box and reapplies the whole list on every core (IPC, as at load).
- `feckless_umode_app_loaded()` returns the app that is loaded now.

The app keeps its grants in a list; entry 0 is the box. A grant can be
read, or read and write. Execute is refused, so nothing outside the box
runs. The same grant asked for twice is accepted. A grant that overlaps
an existing one is refused, because the earlier PMP entry would win. If
the PMP does not take the new list, the old one is put back.
`feckless_umode_unload()` already clears every grant, so the next app
starts with its box alone. The window's `[lo, hi)` is unchanged: a host
call still accepts pointers into the box only, and the framebuffer is
for the app to draw in.

`feckless_box_calls` gets `gfx_fb`, `gfx_w` and `gfx_h`. `gfx_fb()`
asks for the grant, read and write, then returns the host's address. If
there is no framebuffer yet, or the grant is refused, it logs the
reason and returns NULL. gfx allocates the buffer with
`heap_caps_aligned_alloc(128, ...)`, and 720 × 1280 × 2 bytes is a whole
number of the P4's 128-byte PMP granules, so the grant covers exactly
the buffer and no neighbouring allocation. A buffer that wasn't on the
granule would be refused by `feckless_umode_pmp_apply()` (0013's check).

Host tests: `box_calls_test` (107 calls) checks the grant `gfx_fb()`
asks for: the exact range, R|W and never X, NULL when refused, and no
request when there is no framebuffer. `feckless_umode_app_grant()` runs
only under ESP-IDF and is not host-tested; the PMP plan it uses already
has host tests for up to 8 grants.

### u-feckless-0023 -- threads in a box

This is step 1 of the plan for running Lothesome in a box, and the last.
Lothesome's `app_main` starts a capture task with
`xTaskCreatePinnedToCore()`, then loops on drawing. Until now a box had
one context and one window.

`feckless_umode_app_spawn()` starts a thread:
- A slot (up to 8), a stack from the box's heap (1 KB to 1 MB, 16-byte
  aligned), and a 16-byte block for its `errno`.
- A window copied from the app's: the same box range and calls, but its
  own context, with `pc` = fn, `a0` = arg, `ra` on the exit stub and `tp`
  on its block.
- A host task of its own, with an 8 KB internal stack, on the requested
  core. The priority is clamped to the RTOS's range.

Each thread's host task runs `feckless_umode_run_default()` on its
window. When the thread ends, its box allocations are freed and the app
is told. The windows live in the app struct, in internal RAM, so the
program cannot reach them.

**Locking.** Every window's ext hook is now `app_ext()`, which takes the
app's recursive mutex around the call. The box's heap and the statics in
the storage and audio calls therefore see one thread at a time. The
exception is a call flagged `FECKLESS_UMODE_CALL_UNLOCKED` (a new
`flags` field in `feckless_umode_call_t`, 0 by default). Those are the
calls that share no state between threads and may block: `vTaskDelay`,
the delays and clocks, `feckless_box_log`, libgcc's value helpers, the
audio reads and writes that wait (`audio_out_capture_read`,
`_monitor_write`, `uac_write`, `uac_mic_read`), and the queries that
only read a driver flag. Without this, the capture thread sitting in a
read for up to 2 s would hold up every call the drawing thread makes.
`feckless_box_calls`' table uses the new `FNU()` for those entries.

**Ending.** `feckless_umode_app_run()` still runs the constructors and
`app_main`. When `app_main` ends it waits for the threads, because an
IDF `app_main` may return and leave its tasks running. The first end
that isn't EXIT is the app's; a KILLED caused by the stop itself
doesn't count. Once there is one, the app is stopping: `app_ext()`
answers every thread's next host call with KILLED, and `app_run`
waits up to `FECKLESS_UMODE_STOP_WAIT_MS` (3 s, longer than any host
call may wait) for the rest.

A thread that makes no host call can't be stopped, because its window
holds interrupts off on its core. In that case the app is marked stuck.
`feckless_umode_unload()` then refuses it with a log line: revoking its
PMP grant would mean an IPC to a core that won't take one. Only a reset
recovers.

**errno.** `feckless_box_libc`'s `__errno` returns the word at `tp`,
falling back to its one static when `tp` is 0, as under a launcher from
before this patch. `run_one` sets `app_main`'s `tp` to a block allocated
at load. Nothing else in a boxed ELF uses `tp`.

**vTaskDelete.** `vTaskDelete(NULL)` is `src/box_task.c`: SYS_EXIT 0,
the same as returning from the thread's function. A non-NULL handle is
ignored, because the host could not end another thread mid-window. The
handle `xTaskCreatePinnedToCore` writes is 1 + the slot.

**Also.** `uac_generation` (Lothesome uses it to notice a replugged
microphone), as an unlocked call.

**Cost.** Each running window holds interrupts off on its core. Two
threads both computing between host calls hold off both cores. For
Lothesome that's the drawing thread on one core; the capture thread
spends its time in unlocked reads.

**Testing.** `box_calls_test` (109 calls) checks
`xTaskCreatePinnedToCore`'s arguments, the handle written into the box,
a handle pointer outside the box refused before any spawn, a refused
spawn returning -1, and which calls are unlocked and which are not.
`feckless_umode`'s tests pass with the new field. Compiled for the P4,
`__errno` is `mv a5,tp` and a branch, and `vTaskDelete` is `li a7,4;
ecall`. The spawn, join and lock code in `umode_load.c` runs only under
ESP-IDF and is not host-tested.

### u-feckless-0024 -- box_storage.c builds without fast seek

This is the first ESP-IDF build of Lothesome's box (u-lothesome-0002):

```
box_storage.c:149:31: error: 'FIL' has no member named 'cltbl'
```

FatFs's `FIL` has `cltbl` only with `FF_USE_FASTSEEK`, which is
`CONFIG_FATFS_USE_FASTSEEK`. Spurious sets it; Lothesome does not, and
has no reason to. Every other use of `cltbl` in `box_storage.c` was
inside `#if FF_USE_FASTSEEK`, but `c_f_open`'s clearing of the app's
copy was not. It is now guarded too. `c_f_lseek` also gets `(void)w`,
since only the fast-seek branch reads `w`.

The test fake's `ff.h` now drops `cltbl` the way FatFs does when
`FF_USE_FASTSEEK` is 0. The test Makefile has a `nofastseek` target,
part of `run`, that compiles `box_storage.c` that way with `-Wextra
-Werror`. Before this fix, it reproduced the board build's error.

### u-feckless-0025 -- double maths as host calls, and the last float names

Lothesome's ELF built and passed both checks (72 imports), then failed
to load on the board:

```
E (957) ELF: Can't find common sqrt
E (958) feckless_umode: esp_elf_relocate: -88
```

esp-dsp's set-up calls `sqrt()`, the double version. The ABI exports
it, so abicheck passed. It isn't in `inapp.txt`, so boxcheck passed.
But it wasn't in the box's call table either. Neither check knows that
table.

The P4's FPU is single-precision, so a double is soft-float whether the
app or the host computes it. `feckless_box_calls` now answers every
double libm name the ABI exports with the host's libm. They are values
in register pairs, like the libgcc helpers already in the table:
`sqrt`, `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `sinh`, `asinh`,
`exp`, `log`, `log10`, `floor`, `ceil`, `round`, `fabs`, `atan2`,
`pow`, `fmod`, `ldexp` (a double and an int) and `lround` (a 32-bit
long). All are unlocked, since they share nothing. The table now has
130 entries.

The float names the ABI exports that 0020 did not cover are now in
`box_math.c`: `ldexpf`, `rintf` (ties to even, by the 2^23 trick),
`hypotf` (scaled by the larger argument) and `cbrtf` (exp2/log2 and one
Newton step). Measured against the host: cbrtf 0.9 ulp, hypotf 1.9
ulp, rintf exact. They are added to `inapp.txt`. With these, every
libm name in `exports.txt` is either in the box's libc or in its
call table.

Host tests: `math_test` covers the four new float functions and their
special values. `box_calls_test` calls `sqrt`, `pow`, `atan2`, `ldexp`,
`lround` and `log(-1)` through the table and checks all 21 names are
present.

*Closed by u-feckless-0026:* `boxcalls_names.txt` lists the box table's
names, `boxcheck.cmake` fails a boxed ELF that imports one in neither it
nor `inapp.txt`, and the host test keeps the file and the table in step --
so a missing name is caught at build, not at load.

### u-feckless-0026 -- esp_err_to_name, and the build checks what the box answers

The next load failure, after 0025:

```
E (963) ELF: Can't find common esp_err_to_name
```

Lothesome logs `esp_err_to_name(err)`. That function returns a pointer
to a host string, which the app can't read, so it can't simply be
passed through. `feckless_box_calls` now copies the name into a
48-byte buffer in the box and returns that. There is one copy per code,
kept for the app's life, so a pointer the app holds still names the
same error later. Up to 16 codes are kept; after that the last buffer
is reused. `feckless_box_calls_end()` drops the copies.

This is the second load to fail on one missing name at a time, so
the build now checks for it. `feckless_box_libc/boxcalls_names.txt`
lists every name in the box's table, one a line (131, including
`feckless_umode`'s heap calls and the data entries). `boxcheck.cmake`
now fails a boxed ELF that imports a name in neither that file nor
`inapp.txt`, and lists every such name at once. The load would fail
on each of them. `feckless_box_calls`' host test checks that the file
and the table hold exactly the same names, and `box_calls_test
--names` prints the table to regenerate the file. That keeps the two
in step.

Exercised with a stand-in readelf:
- an in-app name imported (`memcpy`): refused, as before;
- `mystery_call`: refused by the new check, naming it;
- `sqrt` and `esp_err_to_name`: pass.

`box_calls_test` also checks the copy: it is in the box, holds the
right text, is a separate buffer per code, and the same buffer comes
back for the same code.

### u-feckless-0027 -- libgcc's float conversions in the app

0026's boxcheck did its job on Lothesome's next build. Instead of a
load failure on the board, the build failed and listed all three
names:

```
imports names the box does not answer ...:
  __issignalingf
  __extendsfdf2
  __floatdisf
```

`__extendsfdf2` (float to double) and `__floatdisf` (int64 to float)
are libgcc helpers that take or return a float in `fa0`. The trap
saves only the integer registers, so they can't be host calls; 0006
already noted this. They also can't be copied out of `libgcc.a`,
because they aren't position-independent.

So `feckless_box_libc` gets its own `src/box_fpconv.c`, covering the
five conversions of that kind: `__extendsfdf2`, `__floatdisf`,
`__floatundisf`, `__fixsfdi` and `__fixunssfdi`.
- They work on the bits, with no float arithmetic the compiler could
  turn back into a call to one of them.
- Leading zeros are counted by hand. `__clzdi2` is a host call, and
  `__builtin_clzll` would reach for it.
- int-to-float rounds to nearest, ties to even, as the FPU does.
  float-to-int truncates and saturates as RISC-V's `fcvt` does, with
  NaN going to the largest value.
- `__extendsfdf2` keeps a NaN's payload and sets its quiet bit.

The same file has `__issignalingf`: newlib's float NaN classifier,
which the toolchain's headers reach.

Compiled for the P4 with `-fPIC`, `box_fpconv.o` imports nothing at
-O2 or -O0, and at -Os only `__ashldi3`/`__lshrdi3`, which the app
already links from libgcc's subset. All six names are added to
`inapp.txt`.

`test/fpconv_test.c` compares them bit for bit with the host's own
conversions, about 9 million cases:
- every float whose top 16 bits vary, with random low bits, through
  `__extendsfdf2` and both fix functions (the fix functions within
  range);
- 8 million random 64-bit integers through both float conversions;
- the rounding edges (2^24 + 1, a halfway carry, the INT64 extremes),
  the saturation cases, and `__issignalingf` on a signalling NaN, a
  quiet one and a number.

### u-feckless-0028 -- the FPU is on before a window

Lothesome loaded, set up the board and its capture, then ended:

```
E (1798) standalone: the analyzer ended: reason 1, illegal instruction at 0x480066f2
```

That is about 0x1e into the ELF's entry: `app_main`'s first float
instruction, in its prologue or its first float code. Spurious never
got here because it uses almost no float. ESP-IDF enables the FPU per
task, lazily: a task starts with `mstatus.FS` Off, its first float
instruction traps in M-mode, and the port turns the FPU on for that
task and saves its float state from then on. The 0016 panic's
`MSTATUS 0x00011880` showed FS = 0 in the host task. A window builds
U-mode's mstatus from the host task's, so in U-mode that first float
instruction is the program's illegal instruction, and nothing turns
the FPU on.

`feckless_umode_ops_t` gains two optional hooks.
- `fpu_on` is called before every window, in the host task. On the P4
  it reads `fcsr`, which is a float-state access: with the FPU off it
  takes the RTOS's lazy-enable trap there, in M-mode, as any task's
  first float use would. It writes no float register, and those may
  hold the program's values: the FPU registers are the host task's,
  which is how the RTOS saves them across task switches.
- `fpu_off` reads `mstatus.FS`. If a window ends on an illegal
  instruction while FS is Off, the task was switched out between
  `fpu_on` and the window and came back with the FPU off. The window
  is retried at the same pc, with `fpu_on` first, up to 4 times. After
  that, or with the FPU on, the illegal instruction is the program's
  fault, as before.

`feckless_umode_run_default()` sets both hooks when
`SOC_CPU_HAS_FPU`.

Between windows the float registers are left alone, apart from what
the host's own C code does across a host call. That follows the
calling convention: fs0 to fs11 are kept, and ft and fa are the
caller's to lose. A window holds interrupts off, so it ends only on an
ecall or a fault, never in the middle of the program's float work.

Host test: `umode_run_test` checks that `fpu_on` is called before each
window, that two FPU-off faults are retried at the same pc and the run
then exits, that with the FPU on the first illegal instruction is a
fault, and that a fifth fault in a row with it off is a fault.

*Assumed, not checked here:* that IDF 6.1's RISC-V port lazy-enables
the FPU on an M-mode illegal instruction, as described above. If it
doesn't, `fpu_on` would panic the host task on its first window, with
an illegal instruction at `op_fpu_on`.

### u-feckless-0029 -- what a box's host calls cost (diagnostic)

In the box, Lothesome draws at about 28 FPS against about 40 before:
`draw 29 ms (bars 17, blit 12)`. Code inside the box runs at full
speed, so the cost is most likely in host calls. Each is a trap there
and back, plus the lock. Soft-float doubles stand out: outside a box
`__muldf3` is a local libgcc call, inside one it is a host call per
operation, and Lothesome's meter and weighting are double.

`CONFIG_FECKLESS_UMODE_CALL_STATS` (new, default n, with
`_SECONDS`, default 5) makes the loaded app log, every period:
- calls per second in total, and milliseconds per second spent in the
  host;
- the 12 busiest calls by time: name, calls/s, µs each, ms/s;
- per thread (`app_main`, then each spawned thread): calls/s and
  ms/s.

The timing is taken in `app_ext()`, around the call and any wait for
the app's lock, so a call blocked behind another thread shows that
wait. The counters are 32-bit atomics, read as deltas, so a wrap does
no harm. They are static, about 32 KB of internal RAM while the option
is on, and are reset when an app loads. The log comes from an
`esp_timer`, started at load and deleted at unload. Cost per call: two
`esp_timer_get_time()` reads and four atomic adds.

`esp_timer` joins `feckless_umode`'s PRIV_REQUIRES. With the option
off, nothing is compiled in.

Not host-tested: it lives in `umode_load.c`, which runs only under
ESP-IDF.

### u-feckless-0030 -- gfx_fb, gfx_w and gfx_h cheap

0029's call stats on Lothesome, in the box at 26 FPS:

```
host calls, last 5.0 s: 107099/s, 1387.2 ms/s in the host
  audio_out_capture_read       399/s 1525.01 us each  608.2 ms/s
  gfx_blit                      31/s 12137.20 us each  373.8 ms/s
  gfx_fb                     24492/s    5.89 us each  144.2 ms/s
  gfx_w                      24492/s    5.59 us each  137.0 ms/s
  __adddf3                   49052/s    1.19 us each   58.4 ms/s
  app_main: 52057 calls/s, 699.5 ms/s in them
  thread: 55043 calls/s, 688.0 ms/s in them
```

The capture read and the blit are waits (for samples, and for the
panel's DMA), as they were outside the box. The new cost is
Lothesome's `repaint_rows()`, which asks for `gfx_fb()` and `gfx_w()`
for every column it paints: about 940 times a frame each, roughly
11 ms of a 31 ms frame. That's the app's to fix (u-lothesome-0003).

The box side was also needlessly dear. A bare trap costs about 1.2 µs,
which is what `__adddf3` shows. These calls cost about 6 µs because
each took the app's lock, and `gfx_fb()` went through
`feckless_umode_app_grant()`'s search every time. Now:
- `gfx_fb()` remembers the buffer it has granted and returns it
  straight away after that. `feckless_box_calls_end()` forgets it,
  since the grant goes with the app.
- All three are unlocked (FNU). They read gfx's state, and
  `gfx_fb()`'s one write stores the same value from whichever thread
  makes it.

`box_calls_test` checks that a second `gfx_fb()` asks for no grant,
that a new app (after `feckless_box_calls_end()`) asks again, and that
the three are unlocked.

The capture thread's `__adddf3`, 49 000 a second, comes from
Lothesome's sound-level meter, which accumulates in double. At about
58 ms/s on core 1 it doesn't slow the drawing, but moving the meter to
float, or linking soft-double into the app, would remove it.

### u-feckless-0031 -- app_main on the other core

With 0030 and u-lothesome-0003, Lothesome draws at about 48 FPS
(`bars 3.5 ms`), but the panel now flashes the cyan of a DSI underrun.
The call stats explain it: `app_main` makes 3 300 host calls a second,
down from 52 000. The gfx_fb and gfx_w calls that were wasting time
were also ending the drawing thread's windows every few microseconds.
Without them the windows run for milliseconds (the bars, the FFT, the
waterfall). Each window holds interrupts off on its core (u-feckless-
0017), and core 0, where the box ran, is also where the launcher
brought up the panel. IDF's DPI driver restarts the framebuffer DMA
from an interrupt every frame (`mipi_dsi_dma_trans_done_cb`), so a
window of a few milliseconds starves it. This is the same cyan Spurious
showed in its sort.

`feckless_umode_app_run_on(app, core)` runs
`feckless_umode_app_run()` on a host task of its own (16 KB internal
stack, the caller's priority), pinned to `core`, while the caller
waits. With the board brought up on core 0, an app run on core 1
leaves core 0's interrupts alone however long its windows are. The
app's own inits are answered on core 1 by drivers already brought up,
so nothing moves its interrupt there. Threads the app spawns go where
the app asks; Lothesome puts its capture task on core 1 as well. If
the task can't be made, the app runs on the caller as before.

This holds only while the board's drivers were brought up before the
app and away from its core. A driver the app brings up itself, from a
host call on core 1, gets its interrupt on core 1, where windows delay
it. For Lothesome that is the audio (I2S, behind DMA buffers of about
20 ms) and the USB host.

*Not host-tested*; ESP-IDF only. Callers: u-lothesome-0004 (standalone)
and u-avoidant-0002.

### u-feckless-0032 -- where the blit's time goes, and the lock wait

Lothesome in the box, with the capture task on core 0 and drawing on
core 1, runs at 42 FPS. Two figures in the call stats need explaining:
- `gfx_blit` takes 14.4 ms, against about 12 ms when the app ran on
  core 0;
- `touch_get` rises from about 1.2 ms to 8.3–8.8 ms a call while the
  waterfall is shown.

This patch measures before changing anything.

**`CONFIG_FECKLESS_GFX_BLIT_STATS`** (feckless_graphics_handler, new
Kconfig, default n) logs a line every 100 blits: the average blit,
the bands it was split into and their rows, and the time in each part
(see the blit-banding notes in gfx.c):
- waiting for `s_blit_lock`;
- the brightness filter's copy into the scratch;
- `esp_lcd_panel_draw_bitmap()`, retries included;
- waiting for the transfer to finish (`s_blit_done`);
- the one-tick gaps between bands.

A landscape graph 1170 columns wide is about 1170 portrait rows, so
five bands with four `vTaskDelay(1)` gaps, each up to a tick. The
gaps and the filter copy are the likely suspects, but this line will
say. `esp_timer.h` is included only with the option on, so the host
tests build unchanged; `esp_timer` joins the component's PRIV_REQUIRES.

**The call stats** (0029) now report, for each call, how much of its
time was spent waiting for the app's lock while another thread's call
held it: `us each (… waiting for the lock)`. If `touch_get`'s 8 ms is
waiting, it is the lock; if not, it is the touch read or the I2C bus
it shares with the audio codecs.

**And one change:** `gfx_blit` is now unlocked. gfx serialises blits
with its own `s_blit_lock`, so the app's lock added nothing. It did
hold that lock for the whole 14 ms of every blit, during which the
capture thread's locked calls had to wait. `box_calls_test` checks the
flag.

### u-feckless-0033 -- the blit's band gap, in microseconds

0032's numbers, from Lothesome in the box:

```
tab5_gfx: blit, last 100: 14.37 ms each, 4.0 bands of 235 rows: lock 0.02,
          filter 0.01, draw 1.28, done 9.90, gaps 3.07 ms
touch_get   14/s  1194 us each (3.31 waiting for the lock)    [bars]
touch_get   16/s  8127 us each (3.01 waiting for the lock)    [waterfall]
```

**Blit.** About 70% of the time is the transfer itself: four 235-row
bands, 2.5 ms each, with the CPU waiting for the DMA. Another 3 ms is
the three gaps between bands, each a `vTaskDelay(1)`, so each waits for
the next tick. The lock and the filter copy are nothing.

The gaps are the part that can be changed. The band split exists to
stop a whole-strip repaint flashing the panel: the panel's own refresh
DMA must get the bus between bands. Nothing says it needs a whole
tick, though. `CONFIG_FECKLESS_GFX_BLIT_GAP_US` (default 0, the old
tick) instead waits that many microseconds with `esp_rom_delay_us`,
in the blit's caller, which in a box is a host call on core 1 and
outside any window. Lowering it until the panel flashes, then raising
it, finds the real need. At 300 µs, a 940-row blit should save about
2 ms.

The transfer is 2.5 ms per 235 rows, about 135 MB/s from the shadow
buffer to the panel's. From the stats alone I can't say whether that is
slower than outside the box (about 12 ms a blit then, against 14.4 now).
The measured parts don't include anything the box adds; the box's only
link is that the DMA shares PSRAM with everything else.

**Touch.** The lock is not it: about 3 µs of `touch_get`'s 8.1–8.8 ms
in the waterfall. The time is in `esp_lcd_touch_read_data()`, the I2C
read of the touch controller, which takes about 1.2 ms in the bars view.
That points at the I2C transfer itself waiting in the waterfall, not at
the box. The next step there is timing inside `touch_get` (read versus
get_data), not more box stats.

### u-feckless-0034 -- the PIE unit, for a program that uses it

Defeatist's `boxwin` (u-defeatist-0002 to 0007) runs the player's own
decoders in a box to see how long they compute between host calls. On the
C kernels every format fitted except APE "insane", which decoded at a
third of real time; with the P4's PIE kernels it is playable, and the
first PIE instruction ended the app, three runs out of three:

    boxwin: the PIE self-tests next. If the app ends here on an illegal instruction, ...
    avoidant: defeatist_boxwin.app.elf: ended (reason 1), 824057 calls, 0 interrupts, 0 core changes

Reason 1 is a fault. The cause was on the panel and was not sent, so that
it was an illegal instruction is what 0028 leads one to expect, not what
was read.

**Why.** The PIE unit is the third thing ESP-IDF's RISC-V port enables
per task and lazily, with the FPU and the hardware loops: a PIE
instruction while `CSR_PIE_STATE_REG` (0x7F2) is 0 raises an illegal
instruction, and `vectors.S` sends it to `rtos_save_pie_coproc`, which
saves the unit's last owner, enables it, makes the task its owner and
pins the task to its core. From a window that trap goes to this
component's vector instead, and came back as the program's fault. 0028
solved the same thing for the FPU by touching it in the host task before
every window.

**What this does.** Three new ops, and one flag in the window:

- `pie_off()` says whether the unit is off (the state register's low two
  bits, as `portasm.S`'s `pie_disable` reads them).
- On an illegal instruction with the unit off, the loop calls `pie_on()`
  and re-enters at the same pc, up to four times between host calls.
  `pie_on()` executes `esp.movx.r.sar a1` in the host task: a PIE
  instruction, so the RTOS's own trap serves it there, in M-mode, and one
  that changes no PIE register. It is what `pie_save_regs` itself uses.
- The first time for a window, `pie_clear()` then zeroes q0 to q7, QACC,
  XACC, the unaligned-load state, SAR, SAR_BYTES and the FFT bit width. A
  task's first use restores nothing, so the program would otherwise read
  what the unit's last owner left: the launcher's vector code, or the app
  before it.
- From then on (`w->pie`) `pie_on()` runs before every window, as
  `fpu_on()` does, since a task switch during a host call leaves the unit
  off. A thread starts with the flag clear: the unit is its host task's.

An instruction that is still illegal with the unit on is the program's
fault, as before. A chip without the unit has no ops and nothing changes.

**Unlike the FPU, only on request.** Owning the unit pins the host task
to its core and, when another task next takes it, puts a save area of
about 220 bytes on the host task's stack. Spurious and Lothesome execute
no PIE instruction and are not touched. The price is one extra trap at a
program's first PIE instruction.

**PIE registers are not kept across a host call.** A host function that
uses the unit leaves its values in them. The kernels that prompted this
are leaf loops that load what they use.

**The FPU's first use has the same hole** as the one `pie_clear()` closes:
0028 enables it and zeroes nothing, so a program's first float read sees
the last owner's registers. Not changed here.

*Checked, on a host:* `make -C components/feckless_umode/test`: the run
loop with scripted ops -- a program that never traps leaves the unit alone;
a first trap turns it on, clears once and retries the same pc; on before
every later window; taken by a "task switch" and given back without a
second clear; illegal with the unit on is a fault; off and staying off
gives up after four; no ops, a fault as before. Five breaks of the loop
(on for every program, retry without asking, clear every time, no retry
count, flag never set) each fail it. The three ops compiled alone with
riscv32-esp-elf-gcc esp-15.2.0_20251204, the toolchain of the board build,
at `-march=..._xesploop_xespv2p1` (a P4 before revision 3, as the Tab5's
v1.3 is) and `..._xespv`, -Wall -Wextra -Werror: all fifteen PIE
instructions assemble, with different encodings for the two.

*Not checked:* an ESP-IDF build of this component; a board. **Whether a
PIE instruction executes in user mode at all once the unit is enabled** --
nothing read says the enable is per privilege level, and nothing says it
is not. The `EXT_ILL` CSR (0x7F0), which `vectors.S` reads and clears to
tell a coprocessor trap from a real one, is left as the window's trap set
it; the next M-mode coprocessor trap reads it, which at worst is one
spurious enable. With `CONFIG_FECKLESS_UMODE_PREEMPTIBLE`, an interrupt in
a window goes through `rtos_int_enter`, which turns the unit off for the
ISR; on a task switch it comes back off and the retry gives it back. Not
run.

*What to look for on a Tab5*, with the launcher rebuilt against this and
`defeatist_boxwin.app.elf` as it is: after `the PIE self-tests next`,
`boxwin: PIE works in a box; the PIE kernels` and a second table whose
lines have `PIE` after the format. `52 ape-insane.ape` above 1.00x is the
point. If it still ends with reason 1 there, the unit is not usable from
user mode by enabling it, and the panel's line (cause, pc, value) says
which instruction. `PIE ran in a box and FAILED its self-test` would mean
it executes and computes wrongly, which would be this patch's clearing or
a register it does not know of.

### u-feckless-0035 -- 0034 on a board: PIE runs in a window

Documentation only. Avoidant's `umode` branch (de52693) rebuilt against
30a47bf, on a Tab5 (ESP32-P4 v1.3), with Defeatist's
`defeatist_boxwin.app.elf` unchanged from the runs that had ended at this
point three times:

    boxwin: the PIE self-tests next. ...
    boxwin: PIE works in a box; the PIE kernels
    boxwin: .../52 ape-insane.ape: ape 5000 PIE 44100 Hz x2, 30000 ms of audio in 16350 ms (1.83x); 1340 windows, longest 14.7 ms ...
    boxwin: === boxwin: done ===

What 0034 left open is answered: **a PIE instruction executes in user
mode once `CSR_PIE_STATE_REG` is set**; the enable is not per privilege
level. `ape.h`'s and `dsd.h`'s self-tests, which run the vector kernel
against the C one on random data, both pass in the box, so the registers
`pie_clear()` zeroes are not ones the kernels needed kept, and the unit
computes there as it does in M-mode. Fifteen files then decoded on the
PIE kernels across some 22,600 windows with the unit switched on
before each; the app ended by returning. The C kernels' figures before the
self-test were the same as in the runs without this patch, so a program
that has not yet used the unit is not slowed.

APE "insane" went from 0.36x of real time to 1.83x and its longest window
from 75 ms to 14.7 ms; DSD256 from 2.06x to 2.90x (u-defeatist-0008 has
the table).

*Not exercised by that run:* a second thread using the unit; an app after
one that used it (the clear on first use); `CONFIG_FECKLESS_UMODE_PREEMPTIBLE`;
a task switch taking the unit between `pie_on()` and the window, which the
retry is for and the host test scripts. The FPU's first-use hole (0034) is
as it was.

### u-feckless-0036 -- double arithmetic in the app

**What it cost as a host call.** The P4's FPU is single precision, so
`a + b` on doubles is `__adddf3(a, b)`. libgcc's double routines would not
link into a boxed app (0005), so the box answered them (0025): a trap
into the launcher and back for each operation. Lothesome's level meter
lost a third of its frame rate to it (0029). Defeatist's DSD filter
design, which is a Kaiser window and a Bessel series in double, took 215,
402 and 590 ms in a box for DSD64, 128 and 256 (u-defeatist-0007), a pause
at the start of every such track.

**Why libgcc's could not be used**, checked again with riscv32-esp-elf
esp-15.2.0_20251204 at rv32imafc/ilp32f: `adddf3.o`, `subdf3.o`,
`muldf3.o`, `floatsidf.o` and `floatunsidf.o` are undefined only in
`__clzsi2`, which reaches `__clz_tab` absolutely; given a table-free
`__clzsi2` they link. `divdf3.o` does not: `relocation R_RISCV_HI20
against a local symbol can not be used when making a shared object`, and
the linker then dies on signal 11. It has a table of its own. So one of
the four would have stayed a host call, and the series that prompted this
divides once a term.

**What this adds.** `src/box_softdouble.c`, this component's own, compiled
with the app: `__adddf3`, `__subdf3`, `__muldf3`, `__divdf3`,
`__floatsidf`, `__floatunsidf`, `__floatdidf`, `__floatundidf`, and the
three bit counts `__clzsi2`, `__ctzsi2`, `__clzdi2` that the box also
answered. The eleven names are in `inapp.txt`, so a boxed ELF that still
imports one fails `boxcheck`. `feckless_box_calls`' table keeps all of
them, for an ELF built before this.

- IEEE 754 binary64, round to nearest, ties to even. No exception flags
  and no other rounding mode; libgcc's have neither on this target.
- A NaN result is `0x7ff8000000000000` whatever the operands' payloads:
  RISC-V's canonical NaN, which is what libgcc returns there.
- The doubles are handled as their bits throughout. The file uses no
  double operator, no 64-bit divide and no bit-count builtin, each of
  which would be a call to itself or to a host call. The quotient is 55
  bits by subtraction, one a step.
- Add, subtract and multiply are a few dozen instructions. Divide is 54
  steps of a 64-bit shift, compare and subtract, perhaps a couple of
  microseconds: slower than libgcc's, and not measured against the trap it
  replaces.

**Not in this patch.** The double libm names (`sqrt`, `sin`, `exp`, ...,
0025) and the four 64-bit divisions (`__udivdi3` and its kin) are still
host calls. The comparisons and the conversions to an integer were
already in the app, from libgcc (0005).

*Checked, on a host:* `make -C components/feckless_box_libc/test`.
`softdouble_test` runs each function against the host's own double
arithmetic and requires the same 64 bits (any NaN for a NaN): every pair
of 92 edge values -- the zeros, both ends of the subnormal and normal
ranges, one and its neighbours, ties, the infinities, quiet and signalling
NaNs -- then random pairs, exponents close together for cancellation, few
significant bits for ties and exact results, and operands and results in
and across the subnormal range; the conversions over 26 edge integers and
four million random ones; the bit counts against the compiler's.
190,034,155 checks, none differing, the same again under ASan and UBSan.
Eight breaks of the file were tried. Seven fail it, by between 462 and
33 million checks: no tie to even; the shift's jam bit; the jam when a sum
carries; the quotient's remainder; the product's low half; the sign of an
exact zero difference; one division step short. The eighth, taking the
rounding increment out of the overflow test, changes nothing: at the
largest exponent a significand that rounds up carries into the exponent
field and makes the infinity by itself, so that half of the test is
redundant. Left in.

*Checked, with the board build's toolchain:* the file compiled at -O0,
-Og, -Os, -O2 and -O3, with and without -fPIC, for
`rv32imafc_zicsr_zifencei_zaamo_zalrsc_xesploop_xespv2p1`, -Wall -Wextra
-Werror. Its only undefined symbols are `__ashldi3` and `__lshrdi3`
(variable 64-bit shifts, from -Os up), both already in the app from libgcc
(`libgcc_names.txt`). A position-independent object using every one of the
eleven, linked `-shared -z text --no-undefined` with this file and those
two libgcc members: links, nothing left undefined, no text relocation.

*Not checked:* an ESP-IDF build; `boxcheck` on a real ELF; a board.
**Nothing was executed on RISC-V**: the arithmetic was verified as C on a
64-bit host and the RISC-V object only compiled and linked. That a double
travels in a pair of integer registers as a 64-bit integer does on ilp32f
is how the box's table already passes them (0005), and the functions here
are declared with `double`, so the compiler, not this file, decides.

*What to look for on a Tab5:* an app has to be rebuilt against this; the
launcher need not be. Rebuild Defeatist's boxwin and its DSD lines should
say `set-up` of far less than 215, 402 and 590 ms, with the same decode
speeds and both PIE self-tests still passing (they compare against the C
kernels, whose tables this arithmetic now builds). Avoidant's
`ended ... N calls` for that run should fall from about 824,000 by the
operations that are no longer calls. Lothesome rebuilt should show its
frame rate back toward 40. A wrong result would most likely show as
boxwin's `PIE ran in a box and FAILED its self-test` or as audibly wrong
DSD, since the filter is the heaviest user.

### u-feckless-0037 -- 0036 on a board

Documentation only. Defeatist's `defeatist_boxwin.app.elf` rebuilt
against fbca1cf and run from Avoidant's `umode` branch on a Tab5; the
launcher was not rebuilt, as 0036 said it need not be.

- **It links and loads.** `boxcheck` passed with the eleven names in
  `inapp.txt`, and the ELF ran to its end: `ended (reason 0), 138241
  calls, 0 interrupts, 0 core changes`.
- **The cost it was written against is gone.** The same program's DSD
  filter design, a Kaiser window and a Bessel series in double, took 220,
  410 and 600 ms for DSD64, 128 and 256 as host calls and takes 57, 104
  and 152 ms now: 3.8 times faster. The run before made 824,057 host calls
  in its first pass alone; this one made 138,241 in both.
- **Nothing else moved.** Every decode speed, longest window and window
  count in both of its tables is what it was (u-defeatist-0009).

*Still not shown on RISC-V:* that the results are the right bits. That
program times its decoders and does not check their output, so what
stands behind the arithmetic is 0036's host test. Division's 54 steps
were not timed apart from the rest; the remaining set-up time includes
them and the double libm calls, which are still host calls.

Lothesome, whose meter was the other cost named in 0036, has not been
rebuilt against this.

### u-feckless-0038 -- 64-bit integer division in the app

The last of libgcc's arithmetic that was a host call for a boxed app. RV32
has no instruction that divides a 64-bit integer, so `/` and `%` on one
are `__udivdi3`, `__umoddi3`, `__divdi3` and `__moddi3`; libgcc's reach
`__clz_tab` absolutely (0005) and the box answered them, a trap a
division. A program that keeps time in microseconds divides by 1000
wherever it wants milliseconds, and Defeatist's `dsd_next()` divides a
64-bit position once a block.

`src/box_div64.c`, this component's own, three ways by the divisor:

- dividend and divisor both in 32 bits: one hardware divide;
- a divisor under 65536, which `/ 1000` is: long division in 16-bit
  digits, four hardware divides at most, each of a number that fits in 32
  bits because the remainder carried in is under the divisor;
- anything else: shift and subtract, a bit a step, for as many bits as the
  dividend is longer than the divisor.

Signed division is on the magnitudes, truncating toward zero, the
remainder with the dividend's sign. What C leaves undefined is defined as
the P4's own divide instructions define it: by zero, a quotient of all
ones (-1 signed) and the dividend as the remainder; the most negative
number by -1, itself and 0.

The four names are in `inapp.txt`; `feckless_box_calls`' table keeps them
for an ELF built before. With 0036 this leaves the double libm names as
the only arithmetic that traps.

*Checked, on a host:* `make -C components/feckless_box_libc/test`.
`div64_test` compares all four with the host's own division and, for the
unsigned pair, checks n == q * d + r with r < d besides: every pair of 41
edge values, then six million rounds of random dividends and divisors of
every length against each other, negated, against the edges, with 16-bit
divisors, exact multiples, and quotients of 0 and 1; and the undefined
cases against what this file says they are. 237,049,214 checks, none
differing, also under ASan and UBSan. Seven breaks were tried. Five fail
it, by between 7 and 62 million checks: the alignment one bit short, the
wrong digit in the 16-bit way, the remainder's sign taken from the
quotient's rule, n == d treated as n < d, the last subtraction step
dropped. Two change nothing and are not faults in the test: a divisor of
exactly 65536 sent the 16-bit way still fits (the remainder is under
65536 either way), and the 32-bit short cut removed leaves the other two
ways, which are right for those values too.

*Checked, with the board build's toolchain:* compiled at -O0, -Og, -Os,
-O2 and -O3, with and without -fPIC, -ffunction-sections, -Wall -Wextra
-Werror. No undefined symbol but `__ashldi3` at -Os, which is in the app
from libgcc. **No relocation against any of the four names** in the
object, which is the check that the file does not divide a 64-bit value
itself: on a host that would pass every test and on the P4 it would call
itself for ever. Its only calls are to its own `udivmod`. A
position-independent object that divides and takes remainders, signed and
unsigned, linked `-shared -z text --no-undefined` with this file: nothing
left undefined.

*Checked, on emulated RISC-V, this file and 0036's together:* a
freestanding harness built with the board build's compiler (`rv32imafc`,
-O2) and run under qemu-riscv32 8.2.2. With both files compiled under
other names beside libgcc's own routines, it calls each pair on the same
operands and requires the same bits: every pair of 20 double edge values
and 300,000 rounds of random, close-exponent, subnormal and
few-significant-bit doubles through add, subtract, multiply and divide;
the four conversions from an integer; the four divisions, and by 16-bit
divisors; the three bit counts. 9,563,929 comparisons, none differing --
NaNs included, since on RISC-V libgcc returns the canonical one too. So
what 0036 could only say of a host is now also true where the code runs
as RISC-V instructions, called by compiler-generated code with a double
in a pair of integer registers. Then, with these files as the routines
themselves and libgcc's members for those names out of the link,
Defeatist's `bw_arith()` (u-defeatist-0010) gave the hashes a host's FPU
gives. The harness is not in this patch. An emulator is not the P4, and
its build had neither `xesploop` nor `xespv`.

*Not checked:* an ESP-IDF build; `boxcheck`; a board. How long a division
takes there, either way.

*What to look for:* an app rebuilt against this imports none of the four
(`boxcheck` fails if it does), and Avoidant's `ended ... N calls` falls by
the divisions it made. Defeatist's boxwin from u-defeatist-0010 on prints
the time of a 64-bit division and a hash of a few hundred thousand
results that must be the host's: built against 0037 that is the trap's
time, built against this the division's.

### u-feckless-0039 -- double division by a reciprocal

0036's `__divdf3` took the quotient a bit a step: 54 rounds of shift,
compare and subtract. On the P4, timed in a box by Defeatist's boxwin
(u-defeatist-0011), that was 3,211 ns a divide against 280 ns a multiply
and 356 ns an add, and it was most of what is left of the DSD filter
design (58, 106 and 153 ms), whose Bessel series divides once a term.

**Now.** Mantissas normalised as before, the dividend made at least the
divisor; then, for `d = mb << 11` in (2^63, 2^64):

- a seed for `y = 2^127 / d` from `d`'s top 16 bits plus one, by one
  32-bit hardware divide (`divu`, an instruction, not a call);
- two Newton steps, `y += y (2^127 - d y) / 2^127`, in 64-bit fixed
  point from 32-bit multiplies: about 15, 30, then 60 bits;
- the quotient `q = ma y / 2^62`, one multiply;
- the exact remainder `ma 2^54 - q mb`, modulo 2^64, which is enough
  because the true value is within a few divisors of zero; and `q` moved by
  one while it is negative or not less than `mb`.

Every `y` is below the true reciprocal -- the seed by construction, a
Newton step from below stays below, truncation only lowers it -- so the
error term is never negative and `y` never reaches 2^64. The result does
not rest on that bound: the remainder makes it right whatever the
reciprocal's error. The bound decides only how many times `q` moves.
A divisor that is a power of two is still done by a shift.

*Checked, on a host:* `softdouble_test` as in 0036, 190,034,156 checks,
every one the host's bits, under ASan and UBSan as well. It now also
counts the corrections each division needs after its reciprocal and fails
on more than two. **The most any division needed was one.** Eight breaks
were tried. Five fail it: one Newton step instead of two; the upward
correction removed; the cross terms of the low multiply dropped; the
128-bit multiply's middle carry dropped; the seed taken without the plus
one. The other three do not, and none is a fault in the test. The
power-of-two shortcut removed changes nothing, because the reciprocal
path converges below 2^64 for that divisor too. Dropping the low bit of
the error term, or the borrow between its halves, moves `y` by a unit or
two in 2^64; that is far inside what the correction absorbs, and no
division needed a second correction.

*Checked, on emulated RISC-V:* compiled with the board build's compiler
and run under qemu-riscv32 against libgcc's own `__divdf3`, with 0036's
and 0038's other routines, as before: 9,563,929 comparisons, none
differing. Then `bw_arith()`: both hashes the host's. Counted under the
emulator, one executed instruction at a time, on doubles near one: a
divide is 444 instructions a call where it was 1,101, loop included,
against 235 for a multiply and 263 for an add measured the same way.

*Checked, with the board build's toolchain:* -O0 to -O3, -fPIC, -Wall
-Wextra -Werror: undefined symbols only `__ashldi3` and `__lshrdi3`, in
the app from libgcc as before.

*Not checked:* an ESP-IDF build; a board. From the counts and boxwin's
0011 times, a divide should cost about 1 microsecond on the P4, a third
of what it did. That is an estimate: it takes the P4's instructions as
equal in cost, and a hardware divide and the high multiplies are not.

*What to look for:* boxwin rebuilt against this, `a divide N ns` near
1000 and not 3211, both arithmetic hashes still the host's, and the DSD
`set-up` figures lower than 58, 106 and 153 ms.

### u-feckless-0040 -- 0039 on a board

Documentation only. Defeatist's boxwin rebuilt against 0039 and run from
Avoidant's `umode` branch on a Tab5:

    boxwin: double arithmetic: hash 1beec1c3, the host's; an add 356 ns, a multiply 279 ns, a divide 886 ns, from a 64-bit integer 219 ns

A double divide is 886 ns where 0036's took 3,211: 3.6 times faster, and
better than the 1 microsecond 0039 estimated from instruction counts.
The arithmetic hash is the host's, so some 8,000 divides of every kind of
operand gave the bits a real FPU gives, on the P4. The add, multiply and
conversion times did not move. That program's DSD filter design, which
divides once a term, now takes 42, 78 and 114 ms in a box: it took 220,
410 and 600 with its arithmetic as host calls.

What is left of those set-up times is mostly the double libm functions
(`sin`, `sqrt`, ...), which are still host calls (0025).

### u-feckless-0041 -- double maths in the app: newlib's own, unchanged

With 0036, 0038 and 0039 the arithmetic is in the app. What still trapped
were the 21 double libm names 0025 made host calls: `sqrt`, `sin`, `cos`,
`tan`, `asin`, `acos`, `atan`, `sinh`, `asinh`, `exp`, `log`, `log10`,
`floor`, `ceil`, `round`, `fabs`, `atan2`, `pow`, `fmod`, `ldexp`,
`lround`. Defeatist's DSD filter design, once its arithmetic was in the
app, spent most of its remaining 42 to 114 ms in them (u-defeatist-0012).

**Not a new implementation.** The toolchain's `libm.a` (newlib) has all
21, and the launcher answered them with it. They could not be linked into
an app for the reason libgcc could not: built without `-fPIC`, they reach
their constant tables by absolute address. Linking them into a shared
object fails with 32 `R_RISCV_HI20 against a local symbol`, and with
`R_RISCV_JAL` against `nan`, `expm1`, `log1p` and `__kernel_rem_pio2`.

So `newlib_math/` holds their sources, copied unchanged from Espressif's
newlib (`espressif/newlib-esp32`, esp-4.5.0, 37f7f7d), compiled with the
app. The set is exactly what the toolchain's archive pulls in for those 21
names: 42 members, and `s_copysign.c` besides. The P4 has no double FPU,
so newlib's `ieeefp.h` picks the old fdlibm code for doubles and the
RISC-V overrides fall back to the generic files; these are those files.
Their notices are kept: Sun's fdlibm notice on 41, Arm's BSD-3-Clause on
`math_err.c`, and newlib's `COPYING.NEWLIB`, copied alongside, for
`s_nan.c`, which has no notice of its own. `newlib_math/README.md` says
where each came from.

The 21, and `copysign`, `expm1`, `log1p`, `scalbn`, `finite` and `nan`,
which were in neither the app nor the box's table, are in `inapp.txt`.
`errno` is set as newlib sets it, into the app's own (`box_errno.c`); as
host calls it had been set in the launcher's, where the app could not see
it. `feckless_box_calls` keeps the 21 for an ELF built before this.

*Checked, under qemu-riscv32:* the 43 files compiled with the board
build's compiler, `-fPIC`, and the toolchain's `libm.a` itself, each linked
into the same harness: 200,000 inputs a function -- any bit patterns, the
middle of the range, near zero, the small integers, large, and the edges
-- and `errno` across `log`, `pow`, `sqrt` and `exp`. Every one of the 22
hashes is the same, NaN bits included. So the app gets what the launcher
gave it, to the bit.

*Checked, on a host:* `newlib_math_test` builds the same files for the host
and holds each function's hash to the constant the toolchain's `libm.a`
gave under qemu. fdlibm is double arithmetic and integer bit operations,
so with each operation rounded once x86-64 gives RV32's bits (a NaN hashed
as one pattern: which NaN is the machine's). It passes under gcc at -O0,
-O2 and -O3 -march=native, under clang, and as 32-bit code with SSE.
Five breaks of the copied files each fail it and name the right functions:
a constant of `__kernel_sin` (sin, cos), of `__ieee754_exp` (exp, sinh),
of `__ieee754_rem_pio2` (sin, cos, tan), `round`'s small-number branch
(round), `floor`'s branch for large values (floor, and sin, cos and tan,
whose reduction uses it). Two earlier breaks that changed only a
constant's 21st digit changed no bit, and the test rightly passed them.

*Checked, with the board build's toolchain:* the 43 files and this
component's `box_softdouble.c`, with `__errno` and libgcc's compare and
conversion members, linked into a position-independent object with
`-z text --no-undefined`: nothing left undefined, no text relocation.

*Not checked:* an ESP-IDF build of the component (the CMake loop that adds
the files is unrun); `boxcheck`; a board; how much faster.

*What to look for:* Defeatist's boxwin from u-defeatist-0013 on prints a
third arithmetic line, a hash of these functions that must be the
toolchain's, and their times. Built against 0040 they are host calls',
built against this the routines', and the hash is the same either way.

### u-feckless-0042 -- a window gets its own tp, so errno is the box's

**On a board.** Defeatist's boxwin, built with 0041 and its own
u-defeatist-0013, ended 2 ms into its new maths check, before its first
result, with `ended (reason 1), 34 calls`. Avoidant's panel said:

    The app stopped: store access fault at 0x48570be (0x4ff6feb0)

(the pc as read off the panel, a digit short). 0x4ff6feb0 is internal
RAM, nowhere near the box in PSRAM, and in the range the launcher's own
task stacks and thread areas are in.

**Why.** 0023 gave every thread of a boxed app an errno block in the box
and set `ctx.x[4]`, the thread's `tp`, to it; feckless_box_libc's
`__errno()` returns `tp`. But `feckless_umode_enter` never loaded `tp`
from the context: since 2f7ff30 it has left the user the kernel's `gp`
and `tp` alike, "so that gp-relative addressing and IDF's per-core tp
both work in U-mode". So in a window `tp` was the host task's, and
`__errno()` handed the program a pointer into the launcher's memory.

Nothing found out, because no boxed program had stored an errno: every
function that sets one -- libm above all -- was a host call, which sets
the launcher's. 0041 put newlib's maths in the app, and the check's first
`sqrt` of a negative argument stored `EDOM` through it. The PMP refused
the store, as it should. (A program that only read errno got a word of
the launcher's, also refused; boxwin reads none.)

**Fixed.** `feckless_umode_enter` loads `tp` from `ctx.x[4]` with the
other user registers. `gp` is still the kernel's. Nothing on the trap
path reads `tp` before `.Lkresume` reloads the kernel's from the kernel
frame, and the trap entry already saved the user's into `ctx.x[4]`, so a
thread's `tp` survives host calls and windows on any core. An app that
uses no errno is unaffected; no boxed app reaches IDF code that wants
the kernel's `tp`, since everything of IDF's is behind an ecall.

**This is the launcher's code**, not the app's: Avoidant has to be built
against it. boxwin's ELF needs no rebuild.

*Checked:* `umode.S` assembled with the board build's toolchain against
ESP-IDF 6.1's P4 headers; the new `lw tp, 16(a0)` is the load of
`ctx.x[4]`, in the run of user-register loads before `mret`.
`make -C components/feckless_umode/test` passes (it scripts the run loop
and does not assemble this file).

*Not checked:* a board. With `CONFIG_FECKLESS_UMODE_PREEMPTIBLE`, an
interrupt taken in a window enters through this component's own vector,
which saves and reloads `tp` as the ecall path does; not run.

*What to look for:* boxwin's `double maths: hash d01dbf09, newlib's`
line and the rest of its run, with Avoidant built against this.

### u-feckless-0043 -- where a fault is in the app's ELF

`feckless_umode_app_elf_vaddr(app, addr, &vaddr)`: for an address in the
loaded app's image, the ELF's own virtual address, which `addr2line` and
`objdump` take against the ELF the build linked before stripping. False
for anything else -- the box's heap or stack, a host address.

It is `esp_elf_map_sym()` turned round: on the P4 the loader copies the
loadable segments into one block, `psegment`, standing for the ELF's
addresses from `svaddr` for `segment_size` bytes. The bus-address-mirror
branch (ESP32, S2, S3) is there for completeness and unused here.

Why: a fault's `pc` is a box address that differs from load to load, and
Avoidant showed it on its panel only. The PIE fault (0034) and the errno
fault (0042) each cost a round of asking for that line and a guess at
what was there. With this a launcher can log the offset, and the build
directory answers the rest (u-avoidant-0003).

*Checked, on a host:* the function compiled against elf_loader 2.1.0's
`esp_elf_t`, as 64-bit and as 32-bit code under ASan and UBSan, with an
image block: for every 37th byte the loader's own forward mapping gives,
this gives the ELF address back; one byte before and after the block, a
NULL block and a NULL app give false; the last byte gives the last
address.

*Not checked:* in an ESP-IDF build; on a board.

### u-feckless-0044 -- 0041 and 0042 on a board

Defeatist's boxwin, built against 0041 to 0043, ran to the end on a Tab5
(ESP32-P4 v1.3). Its maths line hashes to d01dbf09, the value of the
toolchain's newlib libm, so 0041's libm in the app gives what the host
calls gave. Times per call: sqrt 2377 ns, sin 11161, exp 6032, log
5490, pow 15558.

Without 0042 the same build hit a store access fault at 0x4ff6feb0, in
the first `errno` write; with it there is none. 0043 has not been seen
on a board, as nothing faulted.

### u-feckless-0045 -- FreeRTOS's locks, queues and stream buffers in a box

Step 1 of putting Defeatist's player in a box (u-defeatist-0022). Its ELF,
built from main/ as the ABI v1 ELF is, imports 413 names; 259 of them a
box does not answer, and 29 of those are FreeRTOS: the player takes and
gives a semaphore at about 300 sites, makes 20 mutexes, sends its PCM
through a stream buffer, and wakes its reindex and recorder tasks with
task notifications. `src/box_rtos.c` answers those 29 and their nearest
siblings, 40 names in all.

- **Objects are the host's.** A queue's control block holds the list
  pointers the scheduler follows; one in the box would let the app aim the
  kernel. Each object's control block is in internal RAM (the P4's
  spinlock), its storage in PSRAM, and the app holds a number. A static
  create's buffers are the app's to scribble on and are not used.
- **Waits are unlocked, in slices.** A thread blocked on a mutex must not
  hold up its siblings' host calls (u-feckless-0023), so every call that
  may wait is `FECKLESS_UMODE_CALL_UNLOCKED`, and waits 100 ms at a time,
  giving up as soon as the app is stopping -- no host call outlives
  `FECKLESS_UMODE_STOP_WAIT_MS`. The object table has a spinlock of its
  own, and each object a count of the unlocked calls inside it: one
  deleted under a waiting thread is freed by the last call to leave.
- **FreeRTOS's assertions are the launcher's panic**, so what it would
  assert on is refused first: a mutex given by a task that does not hold
  it (the IDF builds FreeRTOS without `xQueueGetMutexHolder()`, so the
  holder is kept here), an overwrite to a queue longer than one, an item
  queue taken as a semaphore, a stream buffer's trigger past its size, a
  message buffer too small for its length word, a callback (the host
  cannot run the app's code).
- **Notifications are not the host task's.** The host task that runs a
  thread's window also runs its host calls, and a driver among those may
  wait on its own notification, which an app's `xTaskNotify()` would
  satisfy or swallow. Each thread has a value, a state and a binary
  semaphore here, with FreeRTOS's semantics on top. Index 0 only.
- **Critical sections are one recursive mutex** for the app, the
  `portMUX_TYPE` untouched. A window already runs an app's threads on its
  core one at a time between host calls; the mutex carries that across a
  host call and across cores.
- **Tasks.** `xTaskCreateStaticPinnedToCore` spawns as
  `xTaskCreatePinnedToCore` does (the app's stack and TCB unused). Both
  keep the app's name for `pcTaskGetName`, and both now put a
  `tskNO_AFFINITY` thread on the caller's core: FreeRTOS would be free to
  put it on core 0, where its windows would starve the panel
  (u-feckless-0031). `uxTaskGetStackHighWaterMark` and
  `xTaskGetStackStart` measure the thread's stack in the box;
  `vTaskSuspend` suspends only the caller, until the app stops.

`feckless_umode` gains what that needs: `feckless_umode_app_thread_id()`
(the window's thread: 1 + its slot, `FECKLESS_UMODE_MAIN_THREAD` for
app_main), `_thread_task()` and `_thread_stack()`, and `_stopping()`.
Every thread's stack is filled with `FECKLESS_UMODE_STACK_FILL` (0xa5,
FreeRTOS's byte) at spawn, and app_main's before the first constructor;
app_main's host task is forgotten, under the lock, as it returns.

*Checked, on a host:* `make -C components/feckless_box_calls/test`, 171
calls, against a single-threaded FreeRTOS stand-in (`test/fake_rtos.c`)
that aborts where FreeRTOS would assert: mutex, recursive mutex, binary
and counting semaphores, a queue of 8-byte items front and back, stream
and message buffers, notifications (each action, the take's count down
and clear, the wait's bits), critical sections nested and contended,
every task query, the slicing of a wait (250 ms is three tries, the last
50), a wait forever that gives up when the app stops, pointers outside
the box and tokens the box did not give, and the box's end freeing every
object. Four deliberate breaks -- the holder check, the slicing, the
token's upper bound, the message buffer's size -- each fail it.
`box_rtos.c`, `box_calls.c` and `umode_load.c` compiled with
riscv32-esp-elf 15.2.0 against ESP-IDF 6.1.1's headers at -Wall -Wextra
-Werror. `boxcalls_names.txt` regenerated (171 names).

*Not checked:* an ESP-IDF build of a launcher with it; the waits, the
deferred delete and the spinlock with real threads (the stand-in is
single-threaded); `umode_load.c`'s new functions run; a board.

### u-feckless-0046 -- playback, the battery, the clock and the rest of gfx in a box

Step 2 for Defeatist's player in a box: the drivers and drawing calls its
local playback needs, 43 names.

- **Playback.** `audio_out_write` reads the app's PCM in place: the driver
  copies it into its DMA buffers with the CPU (or hands it to
  `uac_write`, which copies), so a buffer in PSRAM is not a second bus
  master on the framebuffer's memory, the hazard u-feckless-0015 stages
  storage reads for. It is unlocked -- the writer task waits on the DMA
  there -- and takes at most 64 KB a call (370 ms at 44.1 kHz stereo), so
  no write outlasts the stop wait. Format, rate, mute, idle and the route
  besides; the route's name is copied into the box.
- **The battery and the clock**, the bus's number in place of the handle
  as for `audio_out_init`. `battery_trace_arm`'s reason is logged later
  from the trace's own task, so it gets a copy of the host's, never the
  app's pointer, which may be gone by then with the box.
- **polyrsp**, the resampler Defeatist's rateconv uses. Its history and
  coefficients and the pointers to them are the host's, so the app holds a
  number (four at most). It runs on the calling thread's host task in
  M-mode, where interrupts are not held off as they would be in a window.
  Locked: two threads in one resampler could walk its history out of its
  buffer. A call's output is checked to hold the input's exact share
  rounded up and one more, which is what polyrsp may write.
- **gfx**, the screens' other primitives: the filter, the rotation, the
  error-returning blit, polygons (at most `GFX_POLY_MAX_PTS`, copied out
  of the box before gfx sees them), stars, the spinner, the time text,
  tail- and window-clipped text, the right-to-left test, a paragraph's
  rows; the backlight in counts, and `touch_swallow`.

`feckless_box_calls_end()` also closes what resamplers the app left open
and, if it played anything, puts the amplifier back to idle.

*Checked, on a host:* `make -C components/feckless_box_calls/test`, 214
calls: each new call against a recording stand-in, every pointer refused
at the box's edge (a write, a polygon and a resampler's output one frame
past it), the write's 64 KB bound, a resampler past its `max_in`, a closed
one, the box's end closing them and idling the amplifier, which calls are
unlocked. The three changed files compiled with riscv32-esp-elf 15.2.0
against ESP-IDF 6.1.1's headers at -Wall -Wextra -Werror.
`boxcalls_names.txt` regenerated (214 names).

*Not checked:* an ESP-IDF build of a launcher with it; a board.

### u-feckless-0047 -- writing, the paths and the rest of storage in a box

Step 3 for Defeatist's player in a box: the 40 storage names its ELF
imports that a box did not answer, less the storage list's five.

- **Writes go through the staging buffer**, as reads have since
  u-feckless-0015. stdio passes a request at least its buffer's size
  straight to FatFs, which would DMA it out of the box in PSRAM while
  the panel scans the framebuffer there; so `fwrite` copies 8 KB at a
  time into the internal staging buffer and writes from that. `fflush`,
  `rewind`, `remove`, `rename`, `mkdir`, `rmdir`, `stat` and `utime`
  (one picolibc on both sides, so one `struct stat`), `rewinddir`. Paths
  are whatever the app names, for writing as for reading: the box keeps
  the app out of the host's memory, not out of the card's files.
- **storage_io's files.** `storage_io_open` is `fopen` with a DMA-capable
  buffer from storage_io's pool; the app gets a FILE number like
  `fopen`'s, and either close gives the pool slot back. `_fread` and
  `_read_at` (its 64-bit offset in a1/a2) go through the staging buffer a
  slice at a time, each under storage_io's lease for the class asked --
  the decoders' playback reads among them.
- **FatFs's directories**, as a `FIL`: the real `FF_DIR` is the host's (it
  points at the volume's `FATFS`), found by the address of the app's;
  a `FILINFO` holds no pointer and is copied whole. `f_chmod` for
  `storage_mark_hidden`'s callers.
- **The rest of the storage handler**: the label (copied into the box),
  the hidden test and mark, the SD and USB info snapshots, USB power and
  busy, and the background, readers and brief holds -- each given back at
  the end if the app left it taken, and a brief release never one the app
  did not take, since that count is the volume's and shared.
- **The storage list is not here.** `storage_list_read` calls the app's
  filter for every entry, and the host does not run the app's code; an
  app links feckless_storage_handler's `storage_list.c` into itself,
  where it runs over `f_opendir`, `stat` and the rest of these.

Sixteen FILEs now (eight before; Defeatist keeps more open), four FatFs
directories.

*Checked, on a host:* `make -C components/feckless_box_calls/test`: 246
calls; box_storage's own test writes a file of 20012 bytes in slices and
reads it back, stats, renames, `utime`s and removes it, makes and removes
a directory, rewinds one, reads through storage_io at an offset across
slices with no read landing in the box, refuses a negative offset and a
short read, closes a storage_io file with `fclose`, walks a FatFs
directory and rewinds it, and checks the end gives back every new hold,
pool slot and directory. `box_storage.c` compiled with riscv32-esp-elf
15.2.0 against ESP-IDF 6.1.1's FatFs and VFS headers at -Wall -Wextra
-Werror. `boxcalls_names.txt` regenerated (246 names).

*Not checked:* an ESP-IDF build of a launcher with it; a board; writes on
an exFAT card past 2 GB (`fwrite` is stdio's, `stat`'s size is
`off_t`).

### u-feckless-0048 -- the rest of libc in the app, a bigger heap table, and a few host calls

Step 4 for Defeatist's player in a box: what its ELF imports from libc
that a box had nowhere to put, the heap's bookkeeping for an app with
many small blocks, and four calls.

**In the app** (feckless_box_libc, `inapp.txt`):

- `strtod`, `strtof`, `atof` (`src/box_strtod.c`). picolibc's do not link
  into a shared object, and Defeatist's cJSON parses every number with
  strtod. Decimal, hexadecimal, inf and nan. Up to 15 digits and a power
  of ten up to 22 is one correctly rounded operation; past that 10^e is
  5^e * 2^e, 5^e built in double-double arithmetic (products split by
  Veltkamp's method, no fused multiply-add assumed), the digits scaled
  there and the power of two applied last.
- `strdup`, `strndup`, `strerror`, `strftime` (`src/box_string.c`):
  strftime in the C locale, %Z "UTC" and %z "+0000".
- `sscanf`, `vsscanf` (`src/box_scanf.c`): C11's conversions over this
  component's strto* family, all but `L` (long double is a quad on
  ilp32f, and nothing here makes one).
- `fputc`, `putc`, `fputs`, `fprintf`, `vfprintf`, `fgetc`, `getc` and
  `stdin`, `stdout`, `stderr` (`src/box_stdio.c`). Formatting is the app's;
  the bytes go to the host through `fwrite` and `fread`, a string a call.
  The standard streams are numbers the host never gives a FILE, and
  writes to them go to its console through `putchar`, as printf's do.
- The heap's figures (`src/box_heap.c`): `heap_caps_get_free_size`,
  `_minimum_free_size`, `_largest_free_block`, `_total_size`, `_info`,
  `_print_heap_info`, all from one new host call, and
  `heap_caps_register_failed_alloc_callback`, whose hook the in-app
  `heap_caps_*` allocators now call -- the app's own code, run in the app.

**feckless_umode:** a box's allocation table had 256 entries, inline in
the app struct in internal RAM. A JSON tree, a station list or a set of
strings runs out of those long before it runs out of bytes. The table is
now a pointer; the box keeps its own 256 until `feckless_box_set_table()`
gives it a bigger one in host memory, and `feckless_umode_load()` gives
every app `FECKLESS_UMODE_BOX_ALLOCS` (8192) in the host's PSRAM, 64 KB.
`feckless_box_stats()` and the `feckless_box_heap_stats` call report the
heap's free bytes, largest gap and least free (the box now counts bytes
allocated as it goes).

**feckless_box_calls:** `esp_random`, `esp_fill_random` (into the box);
`settimeofday` (the launcher's clock, which an app keeping time from the
RTC or the network sets, as the trusted path lets it); and `esp_restart`,
which ends the app rather than reboot the board -- the launcher is what
comes back, and can run it again.

*Checked, on a host:* `make -C components/feckless_box_libc/test`'s new
`libc48_test`: strtod against the host's on 20 edge cases, 200 000
values of up to 15 digits (all exact) and 200 000 17-digit values across
the exponent range (all equal to the host's); strftime against the host's
in eight formats over 20 000 dates; Defeatist's three sscanf formats
against the host's, and the rest of the language; the stdio wrappers over
stand-in host calls, a format past the 256 bytes kept on the stack; the
heap figures and the failed-allocation hook. `make -C
components/feckless_umode/test`: a table filled to 256, refused a smaller
one, given 1000 and filled to it; the stats after allocation, free and
realloc in place, and against the random test's own count; the call into
the box only. `make -C components/feckless_box_calls/test`: 251 calls.
Every changed file compiled with riscv32-esp-elf 15.2.0 against ESP-IDF
6.1.1's headers at -Wall -Wextra -Werror; the libc files' undefined names
are all in-app or the box's.

*Not checked:* an ESP-IDF build of a launcher or an app with it; a board.

### u-feckless-0049 -- the first boxed Defeatist link: the box section, a stream buffer in place

Defeatist's boxed ELF (u-defeatist-0022), linked against 0045 to 0048,
stopped at the ABI check on one name, and its PCM rings showed 0045
allocating 10.5 MB it did not need to.

- **`feckless_box_heap_stats`** (0048) is imported by feckless_box_libc's
  heap figures, so it is in the ABI's box section now
  (`sections/box.txt`); abicheck refused the ELF without it.
- **A static stream buffer's storage is the app's, in place**, when it
  holds the size asked in the box. It is only the bytes in flight: the
  head, tail and waiting lists are in the control block, which stays the
  host's, so whatever the app writes there is data, never a pointer the
  host follows. 0045 used the host's own storage always, and Defeatist
  hands over three rings of 3.5 MB: 10.5 MB of the launcher's PSRAM, on
  top of the same in the box. Storage past the box still gets the
  host's.
- **Four names in `exports.txt`** that a box answers (0045) and the ABI
  did not list, so an app that calls them passes abicheck:
  `vStreamBufferDelete`, `xStreamBufferGenericCreate`,
  `xStreamBufferIsFull`, `xTaskGenericNotifyWait`. A compatible addition.

With these, the boxed player's ELF passes both checks: 180 imports, all
in `feckless_abi_v1 + feckless_abi_box_v1 + feckless_abi_storage_v2` and
all answered by the box.

*Checked:* `make -C components/feckless_box_calls/test` (251 calls; the
stream buffer's bytes land in the app's storage and its control block is
untouched; storage past the box gets the host's); `cmake -P
components/feckless_abi/test/filter_test.cmake`; `box_rtos.c` compiled for
the P4 against ESP-IDF 6.1.1. Defeatist's boxed ELF built with ESP-IDF
6.1.1 against this branch, the registry's components fetched from GitHub
(u-defeatist-0022 says how).

*Not checked:* a launcher built with it; a board.

### u-feckless-0050 -- the rest of stdio a writer needs, and errno, in a box

What Jinxed Writer's log (its `doclog.c`, u-jinxed-0001) calls that a box
did not answer, and the errno it reads.

- **Six names:** `ferror`, `feof`, `clearerr`, `fileno`, `fsync`,
  `unlink`, all already in the storage section. The log is `fflush()`ed
  and `fsync(fileno())`ed after every append, so that a power cut tears
  the tail of at most one of its twins, and checked with `ferror()`. Its
  export goes in place with `unlink()` and then `rename()`, because FatFs
  will not rename over a file. `fileno()` gives a number of its own,
  `TOKEN_FD` + the FILE's slot. Only `fsync()` takes it, since no other
  fd call is a box's, and a FILE number handed to `fsync()` (or an fd
  to `fclose()`) is refused. A `storage_io_open()` file has a slot like
  `fopen()`'s, so it can be synced too.
- **errno.** No box call set the app's errno before this, so after a
  failed call it read whatever was last stored there. `doclog.c` makes
  its directory with `mkdir()` and treats `EEXIST` as success. It logs
  the errno of a failed `mkdir()` and `rename()`. `box_set_errno()`
  (`box_calls_priv.h`) writes the word at the calling thread's `tp`,
  which `feckless_box_libc`'s `__errno()` returns (u-feckless-0023,
  0042), if that word is in the box. In `box_storage.c`, `fopen`,
  `fclose`, `fseek`, `ftell`, `fflush`, `remove`, `rename`, `mkdir`,
  `rmdir`, `stat`, `utime` and the six above set it on failure. The
  value is the host's errno from the call that failed, or the reason for
  a refusal made before any call: `EFAULT` for a pointer, `EBADF` for a
  number the box did not give, `EMFILE` for no free FILE slot, and
  `EOVERFLOW` for an `ftell()` past the app's `long`. A success leaves it
  alone, as C's do. Both sides are one picolibc, so one numbering.
  `storage_io_*`, FatFs and the directory calls are unchanged: FatFs
  returns its own codes, and the rest were not needed.

*Checked, on a host:* `make -C components/feckless_box_calls/test` (257
calls). box_storage's new `test_writer` plays doclog's sequence over real
files:
- mkdir, and `EEXIST` read back from errno;
- 9000 bytes of a non-periodic pattern written across a slice edge,
  `ferror`/`feof` clear, `fflush`, `fsync(fileno())`, read back to the
  end, `feof` set, `clearerr`;
- the export unlinked and renamed in, and `ENOENT` from unlink, stat,
  rename, remove and fopen;
- `EFAULT` and `EBADF` refusals, FILE and fd numbers mixed up, a closed
  file's fd, `EMFILE` with all sixteen slots open;
- a success leaving errno alone, and a `tp` outside the box -- in a
  second mapping, with a canary, and past the box's end -- not written.

Five changes are each caught: `rc()` setting no errno, `fsync()`
taking a FILE number, `fileno()` returning the FILE number, no
`EMFILE`, `feof()` always 0. Writing errno through an unchecked `tp` is
also caught, as a crash rather than a FAIL. Two of the changes first
failed to compile under `-Werror` and tested nothing; they were redone.
`boxcalls_names.txt` regenerated (257 names).
(0047's `test_writes` pattern, `i * 7`, repeats every 256 bytes, a
divisor of the 8 KB slice, so it would not see a slice written from the
wrong offset; the new test's pattern does not repeat.)

*Not checked:* compiled for the P4, since there is no riscv32-esp-elf
toolchain in this session; only the host's gcc, with `-Werror`, built
it, and the no-fast-seek build. An ESP-IDF build; a board.

### u-feckless-0051 -- styled text in the ABI and in a box

`gfx_draw_text_style()` and `gfx_text_w_style()` (9006, 9008: bold, heavy
and italic, for Jinxed Writer's markdown) have been in
feckless_graphics_handler's public header since v0.9.5. They were not in
`exports.txt`, whose drivers-and-graphics section is meant to be the two
libraries' whole public API, pasted from `tools/feckless_exports.py`. That
section has not been regenerated since 9006 was written.

- **`exports.txt`**: the two names, in their sorted places. This is a
  compatible addition. A trusted launcher's generated table now has
  them too, from the same library.
- **feckless_box_calls**: both answered. The string is checked to 64 KB
  in the box, as `gfx_draw_text`'s is. The style is the seventh argument,
  in a6, so no eighth is needed.

Only these two. Whether the section lacks other names added since
v0.1.0 needs the script run against a build, and there is none in this
session.

*Checked, on a host:* `make -C components/feckless_box_calls/test` (259
calls). Styled text reaches the stand-in with every argument, style
included. A string outside the box is not drawn, and its width is 0.
Heavy's width comes back as the stand-in's. Two changes are each caught:
the style dropped, from the draw and from the width.
`cmake -P components/feckless_abi/test/filter_test.cmake` passes.
`boxcalls_names.txt` regenerated (259 names).

*Not checked:* compiled for the P4; an ESP-IDF build of a launcher
generating its table with the two names; a board.

### u-feckless-0052 -- esp_audio_codec's simple decoder in a box

Defeatist's boxed player (u-defeatist-0022) plays its own decoders' formats
and defines esp_audio_codec's six calls in the app as "not supported", so
FLAC, AAC, Vorbis, Opus and ALAC do not play. The codec is precompiled
without -fPIC and cannot link into an app (Defeatist's 8093); a box is the
only way a boxed app can reach it. `src/box_codec.c` answers the simple
decoder Defeatist uses, where the launcher links the codec.

- **Only where the codec is.** `idf_component_optional_requires()` names
  it (by the manager's name and the bare one), and `box_codec.c` builds
  its table under `__has_include("esp_audio_simple_dec.h")`; without the
  codec, or with `FECKLESS_BOX_NO_CODEC`, the table is empty and an app
  that imports these is refused at load by name, as before. Where it is,
  `feckless_abi_audio_v1` is answered too, so a boxed app can require the
  audio section and pass abicheck.
- **A decoder is the host's**, its state and pointers with it; the app
  holds a number, four at once.
- **The decode runs on the host**, on the calling thread's host task in
  M-mode: a FLAC frame is milliseconds of work, which in a window would be
  milliseconds with interrupts off on the core. `_process`, `_get_info`
  and `_close` are unlocked, so a decode does not hold up the app's other
  threads' host calls; each decoder is busy while one call is inside it,
  a second call waits (giving up when the app stops), and a close of a
  busy one is done by the call inside it as it leaves.
- **The structs are copied in and the results out.** The input bytes and
  the PCM buffer are the app's, checked to lie in the box for their whole
  length, and read and written there by the CPU. Only `consumed`,
  `needed_size` and `decoded_size` are written back -- clamped to the
  lengths the app gave -- never a pointer.
- **A decoder's configuration** is copied into the host, 64 bytes at most,
  and kept for the decoder's life. Of the codec's decoder configurations
  only two hold pointers: ALAC's magic cookie, copied too (4 KB at most),
  and Vorbis's two headers, refused -- an app gives Vorbis in Ogg, which
  needs neither.
- **Registration is the host's and lasts.** The two register calls run
  once each, and a launcher that registered them itself answers
  ALREADY_EXIST, which is success.

The headers this was compiled against are esp_audio_codec's at esp-adf-libs
HEAD, whose include/ is unchanged since 2.5.0 (a791bb9), the version
Defeatist and the launchers pin; so the structs copied are the ones both
sides have.

*Checked, on a host:* `make -C components/feckless_box_calls/test`, 266
calls, against a stand-in codec: registration once, ALREADY_EXIST as
success; a decode in place with the results copied back and the app's
pointers left alone; a short output buffer's `needed_size`; input, output
and structs outside the box refused before the codec is reached; ALAC's
cookie copied out of the box, and refused outside it, too long, or with a
configuration too short for its struct; Vorbis's raw configuration, one
past 64 bytes and a type the codec does not have refused; four decoders
and no fifth; close twice; the box's end closing the rest. Three
deliberate breaks -- the cookie handed over in place, the input's range
check, a close of a busy decoder -- each fail it. `-DFECKLESS_BOX_NO_CODEC`
compiles the empty table. `box_codec.c` compiled for the P4 against the
codec's real headers at -Wall -Wextra -Werror. `boxcalls_names.txt`
regenerated.

*Not checked:* concurrent calls into one decoder (the stand-in is single
threaded); a launcher built with it; a board.

### u-feckless-0053 -- NVS in a box, in the launcher's namespaces

A boxed app had no NVS: Defeatist's boxed player (u-defeatist-0022)
defines feckless_nvs_handler's calls in the app as "nothing stored", so
its volume, brightness, rotation, language and clock correction start
from the defaults on every launch with no card. `src/box_nvs.c` answers
them -- but NVS is the launcher's too: its Wi-Fi credentials, its own
settings, every other app's. So:

- **Only the namespaces the launcher names.**
  `feckless_box_calls_nvs(names, n)`, before `feckless_umode_load()`:
  four at most, 15 characters each (NVS's own limit), copied. A call
  naming any other reads as empty (ESP_ERR_NVS_NOT_FOUND, as on a device
  whose NVS was never written) and refuses a set or erase with
  ESP_ERR_NOT_ALLOWED. Named none -- the default, and what an existing
  launcher gets -- the app has no NVS at all, which is what it had before.
  The whole name is compared; a prefix is not it.
- **The names go with the app.** `feckless_box_calls_end()` forgets them,
  so the next app starts with none unless the launcher names its own.
- **Strings and blobs are copied through the host's heap**, 8 KB at most:
  NVS never writes from the app's memory, which another of its threads
  could change in the middle of the write, and a read reaches the app
  only once NVS has given all of it. A string is copied as measured and
  terminated again by the host. A get keeps the handler's two ways (a NULL
  buffer asks the size; too small a buffer is ESP_ERR_NVS_INVALID_LENGTH
  with the size) and writes nothing past the room the app gave. An
  integer get leaves the app's value alone on a miss, as the handler
  does, so a default put there first survives.
- **Unlocked**: a flash write is milliseconds, and the handler's own lock
  orders the app's threads.
- **`feckless_abi_nvs_v1` is answered**, so an app can require the
  section, which abicheck has it do once it takes any of its names -- as
  a box answers `feckless_abi_storage_v2` without all of storage. Not
  answered: `nvsh_list`, `nvsh_log`, `nvsh_stats` and `nvsh_migrate`,
  which walk or move whole namespaces, the launcher's among them; an app
  importing one is refused at load by that name.

*Checked, on a host:* `make -C components/feckless_box_calls/test`, 280
calls, against a stand-in NVS: the section's version answered; named nothing, nothing found and nothing
written; the launcher's own namespace never read, written or erased by
the app with another named; a prefix of a named namespace refused;
integers, a string and a blob round-tripped, with the blob's size asked
alone, too small a buffer answered with the size and nothing written,
and buffers and strings past the box refused; NVS handed the host's copy,
never the app's memory; erase of a key and of the app's namespace; bad
lists (five names, sixteen characters, an empty name, NULL) refused with
nothing changed; the names gone after the app. Five deliberate breaks --
any namespace taken as named, the blob not copied in, NVS handed the
app's pointer, `nvsh_ready` true with no namespace, the names kept past
the app -- each fail it. `box_nvs.c` compiled for the P4 against ESP-IDF
6.1.1's headers at -Wall -Wextra -Werror; 64 bytes of stack at most.
`boxcalls_names.txt` regenerated.

*Not checked:* a launcher naming a namespace (Avoidant would name
`defeatist` for Defeatist); real NVS; a board.

### u-feckless-0054 -- an app's own calls, for an ELF its own firmware boxes

`feckless_umode_load()` takes any table, so a firmware that embeds and
boxes its own ELF (Lothesome's standalone.c, Jinxed's boxlog) can answer
calls of its own beside `feckless_box_calls_v1()`'s. Jinxed's editor
needs exactly this: its key queue, its sender, its power and settings
are the firmware's, and never a launcher's (u-jinxed-0001, 0011). The
load allowed it. The build did not: abicheck refused any import outside
`exports.txt` and `sections/`, and boxcheck any import outside
`boxcalls_names.txt`.

- **`feckless_abi_box_elf(<name> OWN_CALLS <file>...)`**. Each file is a
  section's format: names one a line, and `@symbol <name>`. Paths
  relative to the project. With no `OWN_CALLS`, the macro passes the
  checks exactly what it passed before.
- **abicheck** (`-DEXTRA_SECTIONS=<file>|<file>`) reads each file as one
  more section, with the same rule. An ELF that takes any of its names
  must refer to its `@symbol`, and the summary line counts it. A file
  with no `@symbol`, a file with a feckless section's name, or a missing
  file fails the build. `feckless_abi_elf()` passes
  `FECKLESS_ABI_OWN_CALLS`, which only `feckless_abi_box_elf()` sets. A
  trusted ELF has no own calls, since a trusted launcher's table is
  generated from the ABI.
- **boxcheck** (`-DANSWERS=<boxcalls_names.txt>|<file>...`) takes the
  files' names and their `@symbol`s as answered. It still refuses in-app
  names and names that nobody answers.
- **Why the symbol:** Avoidant, or any launcher, does not answer it, and
  elf_loader refuses the ELF by that one name at load. Without it, the
  load would fail on whichever own call it met first, which says less.

*Checked, on a host:* `cmake -P components/feckless_abi/test/owncalls_test.cmake`,
24 checks. It runs the real abicheck and boxcheck against the real
`exports.txt`, `sections/`, `feckless_abi.h`, `inapp.txt` and
`boxcalls_names.txt`, with a stand-in readelf printing each case's
imports:
- own calls with their symbol pass, and are counted;
- the same ELF without `OWN_CALLS` is refused, naming them, and
  deleted;
- own names without the symbol, a file without `@symbol`, a file named
  `storage`, a missing file: each refused;
- no own name taken: the symbol is not required;
- two files, each symbol required;
- storage still requires `feckless_abi_storage_v2`;
- boxcheck answers own names and the symbol, refuses them without the
  file, and still refuses an unanswered name and an in-app name.

Six changes are each caught: the own symbol not required, not
answered, the files ignored, a section's name allowed, `@symbol` not
required, and boxcheck reading no answers. Two of the test's own
expectations were wrong at first and were fixed. They did not allow for
CMake wrapping a FATAL_ERROR's text, and a `\+` in a regex lost its
backslash through the test's macro. `filter_test.cmake` still passes.

The two macros were run in script mode with project_elf,
add_custom_command and the toolchain queries stubbed. With
`OWN_CALLS own.txt`, abicheck got `-DEXTRA_SECTIONS=/abs/own.txt` and
boxcheck `-DANSWERS=.../boxcalls_names.txt|/abs/own.txt`. Without it,
`EXTRA_SECTIONS` was empty and `ANSWERS` unchanged.

*Not checked:* an ESP-IDF build with `OWN_CALLS`; a board.

### u-feckless-0055 -- paths copied into the host; a launcher's write filter

Two things, one change.

**A path was used where the app keeps it.** `str()` checked that an
app's string was terminated inside the box and handed back the app's own
pointer, which the host call then read. Another thread of the app,
running in its own window on the other core, could rewrite the string
after the check: past its end, after a launcher's own test of it, or
mid-way through `fopen()`'s reading of it. In `box_storage.c` every path
is now copied once into a host buffer (`path_of()`), and the call uses
only the copy. There are two slots, since `rename` and
`storage_join_path` take two paths. Every call in `box_storage.c` is
locked, so one of the app's threads is in them at a time. The 2 KB
buffer is allocated on first use, in PSRAM if it can be, and kept. Modes
are copied into the handler's stack (`mode_of()`, 8 bytes).

**A box guards the host's memory, not the card's files.** Jinxed keeps
its editor's writes to `/sd/jinxed` (u-jinxed-0004). It did that with
wrappers in front of these handlers, which checked a copy and then
passed on the app's pointer, so the race above went straight past them.
`feckless_box_calls_write_filter(bool (*)(const char *path))` puts the
test where the copy is. It is called on the host's copy of every path
the app would write:
- `fopen` and `storage_io_open` in a mode that writes (`w`, `a`, `+`, or
  anything not starting with `r`);
- `remove`, `unlink`, `rename` (each end), `mkdir`, `rmdir`, `utime` and
  `storage_mark_hidden`;
- FatFs's `f_open` with `FA_WRITE`, `FA_CREATE_NEW`, `FA_CREATE_ALWAYS`
  or `FA_OPEN_ALWAYS`, and `f_chmod`. Their paths are FatFs's
  (`0:/...`), and the filter sees them as such.

A refusal sets errno to `EACCES` (u-feckless-0050), or returns
`FR_DENIED`, with nothing done. Reads are not filtered. There is one
filter per app, as there is one set of NVS namespaces (0053). The
launcher sets it before `feckless_umode_load()`, and
`feckless_box_calls_end()` forgets it. None, the default, allows all.

*Checked, on a host:* `make -C components/feckless_box_calls/test` (280
calls; box_storage all passing). A new `test_filter`, with a filter that
allows `<dir>/ok...`:
- the filter is given a copy outside the box, equal to the app's string;
- eight writing modes refused for fopen and storage_io_open, with the
  file neither made nor truncated;
- remove, unlink, mkdir, rmdir, utime and rename either way refused with
  `EACCES` and nothing done;
- the hidden mark and chmod not reaching storage, and every FatFs write
  bit `FR_DENIED`;
- reads (fopen `rb`, stat, f_open `FA_READ`) not filtered at all;
- every kind of write inside allowed.

The race: the filter rewrites the app's string from `okk.txt` to
`bad.txt` in the box while it runs. The file made is `okk.txt`, what was
allowed, and `bad.txt` does not exist. Two paths keep their own slots
through a rename, and after the app's end the filter is gone.

Eight changes are each caught: the path used in the box (the race and
the copy checks), the filter ignored, only `w` counted as writing,
rename filtering one end, the filter kept past the app, one slot for two
paths, `f_open` filtering `FA_WRITE` alone, and the hidden mark
unfiltered. `box_storage.c` compiles at `-O2 -Wall -Werror=all -Wextra
-Werror=extra` against the test's stand-ins. `boxcalls_names.txt` is
unchanged: no call is added.

*Not checked:* compiled for the P4; a launcher setting a filter (Jinxed's
boxlog will); a board.

### u-feckless-0056 -- the host tests' binaries out of the tree

*(A patch file named `u-feckless-0054-test-the-host-tests-binaries-out-of-the-tree`
was handed over for this, and did not apply: 0054 and 0055 had been taken
by OWN_CALLS and the write filter, and its ARCHITECTURE.md hunk no longer
fitted. That file is void; this is the change.)*

u-feckless-0045 to 0049, 0052 and 0053 were committed with `git add -A`
after their host tests had been built, so each carried the tests'
executables with it (0050, 0051, 0054 and 0055, from another session, did
not): `box_calls_test` and `box_storage_test` (feckless_box_calls),
`libc48_test`, `printf_test` and `strto_test` (feckless_box_libc),
`umode_box_test`, `umode_plan_test`, `umode_run_test` and `stubs.bin`
(feckless_umode) -- x86-64 Linux builds of a session's scratch tree, about
5 MB, and rewritten by every patch after. Worse than the size: `make` in
a fresh checkout can find one of them as new as its sources and run it
instead of building the test from them.

They are no longer tracked, and `.gitignore` names them. Three older
ones, from before the umode work, go the same way: `fittest`
(feckless_image_handler, 0f97931), `smtptest` (feckless_mail, f44a1dc)
and `redirecttest` (feckless_network_handler, 6d9b43f). Nothing else
changes; every test builds from its sources as its Makefile says.

*Checked:* in a clean worktree of the umode branch (at u-feckless-0055)
with this applied, no tracked file under `components/` is an ELF;
`make -C components/feckless_box_calls/test` and
`make -C components/feckless_umode/test` build from source and pass, and
leave `git status` clean.

### u-feckless-0057 -- the rotated blit turned by the PPA

Jinxed Writer runs turned a quarter (GFX_ROT_90), and its first runs in a
box (u-jinxed-0018, 0019) logged `gfx_blit` at about 84 ms for a whole
frame, and 124 ms during a fade. Each keystroke redraws, so the editor
managed about 7 frames a second, and a fast typist filled the keyboard's
queue. The time is `gather_rotated()`: a CPU loop over all 921,600
pixels, each read from a logical column of the PSRAM shadow and written
to the scratch, in 16x16 tiles, three 240-row bands to a frame.

- **`ppa_turn()`** (gfx.c): the band turned by the P4's PPA instead,
  through IDF's `esp_driver_ppa`. It is one SRM operation per band, RGB565
  to RGB565 at scale 1, blocking, from `s_fb` (block `s_w` x rows at row
  `y0`) into the scratch, which is laid out as the CPU leaves it, so
  `esp_lcd_panel_draw_bitmap()` takes it as before. The driver writes
  the input window back from the cache and invalidates the output
  window (ppa_srm.c, IDF 6.1), so nothing here syncs.
- **The angles are crossed.** `PPA_SRM_ROTATION_ANGLE_90` is
  counter-clockwise (ppa_types.h; IDF's SRM test puts the block's top row
  in its left column). `GFX_ROT_90` puts logical row 0 in the panel's
  last column, which is clockwise, so it is the PPA's 270, and
  `GFX_ROT_270` the PPA's 90. 180 is the same either way, and is turned
  too, since it is the same path.
- **The CPU still does the rest:** a band the brightness filter is
  dimming (`brightness_dim565()` is gfx's own curve, and is on only
  during a fade), and every band after the PPA has refused anything. The
  client is registered at the first turn. A refused registration or a
  failed turn is logged once, and the CPU turns that band and every band
  after it. A failed transfer's output is never sent. Each turn is under
  `s_blit_lock`, so the one client is never used by two tasks at once.
- **The scratch is on the cache line now:** `heap_caps_aligned_alloc(128,
  ...)`, with its size rounded up to the line (`BLIT_SCRATCH_BYTES`), as
  the driver requires of an output buffer in PSRAM. 864000 bytes on this
  panel, a whole number of lines already. The shadow has been aligned
  since it was first made for this.
- **`CONFIG_FECKLESS_GFX_PPA`**, default y, turns it off. The component
  requires `esp_driver_ppa`. The bands and the gaps between them
  (`BLIT_BAND_ROT`, u-feckless-0033) are unchanged. The PPA bursts at the
  driver's default of 128 bytes, and both its read and its write of the
  band are PSRAM traffic beside the panel's own refresh, as the CPU's
  were, only shorter. If a board shows cyan frames (an underrun), the
  next patch lowers the burst (`data_burst_length`), or the option goes
  off.
- With `CONFIG_FECKLESS_GFX_BLIT_STATS`, the turn's time is in the
  "filter" figure, where the CPU's gather was.

*Checked, on a host:* `make -C components/feckless_graphics_handler/test`.
A new `blittest` compiles gfx.c as it ships, with the option on, and
replaces the panel with an image that every `draw_bitmap()` is copied
into. At 0, 90, 180 and 270 degrees it blits a whole frame, a 37-row band
at 100, the last 5 rows and one row. Every pixel must be where the
documented map puts it (the one touch.c inverts), and nothing else on
the glass may change.
- `blittest cpu`: the PPA refuses its client. This is today's CPU path
  against the map (26 checks).
- `blittest ppa`: a model of the SRM, which turns counter-clockwise and
  first reproduces IDF 6.1's own SRM test vector
  (`esp_driver_ppa/test_apps`, the 4x4 block at 90) word for word. It
  refuses what the real driver refuses that gfx could get wrong: an
  output buffer or size off the 128-byte line, an output picture larger
  than its buffer, a block outside its picture, a field past DMA2D's 14
  bits. Every rotated blit goes through it, with no refusal. A rot 0 blit
  never reaches it. A dimmed band at 90 and 180 is the CPU's and still
  correct. A failed turn sends the CPU's band, and the PPA is not tried
  again (30 checks).

Seven changes are each caught: 90 and 270 not crossed (either one), no
filter test, a failed turn's buffer sent, the PPA not given up after a
failure, a scratch off the line (the model refuses, and the PPA turns
nothing), and the model turning clockwise (IDF's vector fails). texttest
(424048 checks), bidiline, logcut and brightness pass as before. gfx.c
compiles at `-O2 -Wall -Werror=all -Wextra -Werror=extra` with the option
on and off, and with it on against IDF 6.1's real `driver/ppa.h` and
`hal/ppa_types.h` (release/v6.1 at c1d1695), so the initialisers name the
real fields.

*Not checked:* an ESP-IDF build; a board. What a board should show:
Jinxed's call stats with `gfx_blit` well under 84 ms, the picture the
right way round at 90 and 270 (and 180), no cyan frames while typing,
and no `PPA turn ... failed` line.

### u-feckless-0058 -- stpcpy in the app

GCC turns a chain of `strcpy()` and `strcat()` into `stpcpy()` at -O2:
each call's end is the next call's start. An app that never names
`stpcpy` imports it. It was in neither the box's table nor inapp.txt, so
boxcheck failed the ELF. Jinxed Writer's F1 legend hit this
(u-jinxed-0018), and Jinxed builds its editor with
`-fno-builtin-stpcpy` to step round it.

- **`stpcpy`** is in `src/box_string.c`, beside `strdup`. It is a plain
  loop, and listed in inapp.txt. picolibc's member is not copied in: it
  could not be checked here for position-independence, and the loop is
  four lines.
- **box_string.c is built with `-fno-builtin-stpcpy`** (CMakeLists.txt),
  so GCC cannot make the function a call to itself.
- **No host call:** the box's table never had one, and an ELF built
  before this one never imported it, since boxcheck refused that ELF.

*Checked:* `test/libc48_test.c` checks the returned end, chained calls,
and the empty string: 109 checks, all passing. box_string.c at -O2,
with and without the flag, on the host (x86-64 GCC): no call in
`stpcpy`. *Not checked:* the RISC-V build; Jinxed without its flag (that
is u-jinxed-0028).

### u-feckless-0059 -- the camera in a box; gfx_px and gfx_rotation

Unprofitable Mahjong's `umode` branch (u-unprofit-0001) could not scan a
code: a box answered none of feckless_camera's calls, nor the two gfx
calls its camera view is drawn with, and the game stood in for all eight
itself (`absent.c`) to say there was no camera.

- **`src/box_camera.c`**, in feckless_box_calls: `camera_init`,
  `camera_present`, `camera_start`, `camera_luma_size`,
  `camera_grab_luma`, `camera_stop`, and `feckless_abi_camera_v1`, so an
  app requires the section as a trusted one does. Built where the
  launcher links feckless_camera
  (`idf_component_optional_requires(PRIVATE feckless_camera)`, and
  `__has_include("camera.h")`), as box_codec.c is for the codec; an empty
  table elsewhere, or with `FECKLESS_BOX_NO_CAMERA`. Avoidant's `umode`
  branch links the camera already, for the ABI's section.
  - `camera_init` takes the bus's number and gives the driver the host's
    bus.
  - `camera_grab_luma` asks the host's `camera_luma_size()` what the
    frame is at that step and checks the app's buffer holds it, to the
    byte, before the driver writes there. Not started, the size is
    nothing and the call is ESP_ERR_INVALID_STATE without reaching the
    driver. `w` and `h` are checked first and written only on success.
  - Unlocked, since a grab waits for a frame. feckless_camera is not
    thread-safe, so one flag lets one call into it at a time and a second
    is ESP_ERR_INVALID_STATE.
  - `box_camera_end()` stops a camera the app left streaming.
- **`gfx_px`** (locked, as `gfx_fill_rect`) **and `gfx_rotation`**
  (unlocked, as `gfx_w`) in box_calls.c's own table. `gfx_px` is a trap a
  pixel; Mahjong's view sets a quarter of a million a frame with it, and
  wants `gfx_fb()` in its place (a patch to the game).
- `boxcalls_names.txt`: the nine names, 289 in all.

Still not answered of the board's names: `gfx_landscape`,
`gfx_draw_char`, `gfx_draw_pct_centred`, `gfx_draw_time`,
`gfx_draw_time_dashes`, `gfx_draw_time_neg`, `lcd_panel`.

*Checked, on a host:* `make -C components/feckless_box_calls/test`,
with a stand-in camera (`fake_camera.c`, a 12x8 frame): the bus's number
and no other reaches `camera_init`; no size and no write before a
start; a frame at steps 1 and 2 lands in the buffer and not a byte past
it; a buffer one byte short of the frame at the box's end is refused
and one that ends on the box's last byte is filled; a buffer in the
host's memory, and `w` or `h` outside the box, are refused before the
driver is called; the driver's own error comes back; a camera left
streaming is stopped by `feckless_box_calls_end()`, once. 289 calls in
the test's table, all passing under ASan and UBSan; `nocamera` compiles
the empty branch. *Not checked:* an ESP-IDF build; a board; two threads
at once. What a board should show: Mahjong's Scan a code opening the
view, once the game drops its `absent.c`.

### u-feckless-0060 -- the camera started on the board's core

u-feckless-0059 on a Tab5, in Unprofitable Mahjong's standalone .bin
(u-unprofit-0006; ESP-IDF v6.1-829-g9a97f6c54ec): the game's
`camera_init`, through the box, found the sensor --

    I (2058) sc202cs: Detected Camera sensor PID=0xeb52
    I (2078) camera: sensor found, /dev/video0

-- and Scan a code's `camera_start` did not start it:

    I (70496) camera: 1280x720 UYVY, 2560 bytes a line
    E (70496) dw-gdma: dw_gdma_install_channel_interrupt(636): alloc interrupt failed
    E (70497) CSI: esp_cam_new_csi_ctlr(265): failed to register dwgdma callback
    E (70499) camera: STREAMON: errno 16

The CSI controller takes a DW-GDMA channel, and in IDF 6.1 every
channel's interrupt joins one named group (`bind_by.name = "dw_gdma0"`,
`ESP_INTR_FLAG_SHARED_PRIVATE`). The panel's DSI made that group when
`lcd_init()` ran, on core 0, where a launcher brings the board up.
`esp_intr_alloc_info()` puts a later member on the group's core and
returns ESP_ERR_INVALID_STATE if that is not the core it was called on
-- with no "No free interrupt inputs" line, as here. The boxed app is
on core 1 (u-feckless-0031), and its host calls run there.

`box_camera.c` now makes `camera_init`, `camera_start` and
`camera_stop` on core 0 (`on_board_core()`): in place if the caller is
on it, else on a task pinned there, 16 KB of stack, at the caller's
priority, while the caller waits -- the shape of
`feckless_umode_app_run_on()`. If the task cannot be made the call is
ESP_ERR_NO_MEM and the driver is not touched. The init goes there too,
so whatever interrupts the driver takes are core 0's and no window
holds them off. `camera_grab_luma` stays on the caller's task: it waits
for a frame and copies it. `box_camera_end()` stops a camera the same
way.

Core 0 is a constant here, the launcher's convention
(feckless_umode_load.h). A launcher that brought the panel up on core 1
would want the other.

*Checked, on a host:* `make -C components/feckless_box_calls/test`. The
stand-in FreeRTOS runs a pinned task at once, as if on its core, and
the stand-in camera records the core each call came in on: from an app
on core 1, init, start and stop arrive on core 0 and a grab on core 1;
with no task to be had, a start and a stop are ESP_ERR_NO_MEM and
change nothing, and the app's end still stops the camera; from core 0
no task is made; every semaphore is deleted. 289 calls, all passing.
The cause is read from IDF's source (release/v6.1,
`esp_driver_dma/src/dw_gdma.c` and `esp_hw_support/intr_alloc.c`), not
seen fixed. *Not checked:* an ESP-IDF build; a board. What a board
should show: after `camera: 1280x720 UYVY`, no `dw-gdma` error, and
the view.

### u-feckless-0061 -- the camera in a box, on a board

No code. What a Tab5 showed for u-feckless-0059 and 0060 (80283a8), in
Unprofitable Mahjong's standalone .bin on its `umode` branch
(u-unprofit-0006, 4645fe4; ESP-IDF v6.1-829-g9a97f6c54ec), the game in
its box on core 1:

    I (2075) sc202cs: Detected Camera sensor PID=0xeb52
    I (2095) camera: sensor found, /dev/video0
    I (11990) camera: 1280x720 UYVY, 2560 bytes a line
    I (23177) ui: scanned a code: 17 chars, read 0 after 0 moves, 0 put right
    I (28795) ui: game 3: loaded deal 520379927
    I (28828) ui: game 3: secret Guaranteed Random

- 0059: `camera_init` through the box finds the sensor; frames reach the
  app's buffer and quirc reads a code from them.
- 0060: with the start made on core 0 there is no `dw-gdma: ... alloc
  interrupt failed` after `camera: 1280x720 UYVY`, where 0059 alone had
  it. That the cause was the interrupt group's core is as good as seen.
- `gfx_rotation` is answered (the view asks it every frame). `gfx_px` is
  not exercised: the game writes its view through `gfx_fb()` now.

*Not seen:* the view's frame rate against a trusted run's; the camera
stopped when the view closes, or by `box_camera_end()`; two threads at
the camera; Avoidant's `umode` branch running the same ELF, which wants
its lock moved to this.

### u-feckless-0062 -- a UART, I2C devices and GPIO in a box

For Errant Moving Map, whose GNSS receiver is on a UART and whose
accelerometer is a device on the board's bus (its u-errant-0001 counts
what its ELF imports that a box does not answer). Twenty of ESP-IDF's
driver calls, all in the ABI's core list already, answered in a box by
`feckless_box_calls/src/box_drivers.c`; the README lists them.

- **What an app may have is what the board does not hold**
  (`src/box_pins.h`, no ESP-IDF in it): a deny list of GPIOs and of 7-bit
  addresses on the board's bus, each read from the driver in this
  repository that holds it -- the C6's SDIO and EN, the backlight, the
  touch interrupt, I2S, the bus itself, the card; the codecs, RTC, INA226,
  expanders, both touch controllers, the camera's sensor. GPIO24/25 (the
  USB serial/JTAG PHY) and 34-38 (strapping pins) are from the ESP32-P4's
  datasheet as remembered, not checked against it. Not a list of what the
  Tab5's headers carry: a pin nothing here names is the app's to ask for.
- **UART:** ports 1 to 4; not UART0, and not a port whose driver is
  already installed. No event queue. Installed and deleted on core 0
  (0060's reason: the interrupt belongs where no window holds it off). A
  read is sliced at 100 ms and ends when the app is stopping, and returns
  with the first slice that brought bytes; a write goes 256 bytes at a
  time; `uart_wait_tx_done` waits at most 2 s.
- **I2C:** the bus by the number `tab5io_bus()` gave; a device is a number
  (`0x49324300` + slot, four slots); 7-bit, to 400 kHz; a transfer to
  16 KB each way, 2 s at most. The app's buffers are checked and handed to
  the driver as they are.
- **GPIO:** configuration, direction, level, reset. No interrupts:
  `intr_type` is forced to disabled, and the two ISR calls stay
  unanswered. A handler is the app's function; running one needs the
  launcher to make a window for it, which nothing does yet.
- **At the app's end** (`box_drivers_end()`): UART drivers deleted, I2C
  devices removed, every pin the app configured or routed reset.

*Checked, on a host:* `make -C components/feckless_box_calls/test`, 309
calls (289 before), all passing, under ASan and UBSan: the deny lists
pin by pin and address by address, with the map's 6, 7, 51 and 0x68
free; an install refused for UART0, the LP UART, a queue, a port the
launcher has, and with no task to be had on core 0; made on core 0 with
the host's flags; a configuration copied with its sleep flags cleared; a
held pin anywhere in `_uart_set_pin6` refused; reads into the box, to its
last byte and not past, sliced 100/100/50 for 250 ticks, a forever read
ended by the app stopping; a 500-byte write as 256 and 244; the device
handle a number and not a pointer; a fifth device ESP_ERR_NO_MEM; a
removed device refused; `gpio_config` given POSEDGE reaching the driver as
disabled, the app's copy untouched; and at the end one driver deleted on
core 0 (the launcher's left alone), four devices removed, exactly the four
pins reset. Five changes are each caught (GPIO31/32 freed; the interrupt
type passed through; 0x43 freed; the stopping check gone; pins not
reset). `boxcalls_names.txt` regenerated, +20.

*Checked, for the target:* every source of feckless_box_calls compiles
with riscv32-esp-elf-gcc 15.2.0 against ESP-IDF 6.1.1's headers, with
Avoidant's sdkconfig.defaults, no warnings (registry components from
GitHub, component manager off). And Errant's boxed ELF (u-errant-0003)
links against it: 87 imports, all answered.

*Not checked:* a launcher's link; a board. What one should show, with a
receiver on GPIO6/7: Errant's `gnss: UART1 at 38400 baud, RX GPIO6, TX
GPIO7, PPS GPIO51` after `PPS on GPIO51: ESP_ERR_NOT_SUPPORTED; counting
none`, then fixes; and its `imu:` line for the BMI270.

### u-feckless-0063 -- feckless_box_libc links nothing into a firmware

"Built into the app, never into a launcher," says the component -- but
nothing kept it out of one. An app built Spurious's, Lothesome's and
Errant's way, one manifest for the ELF and for the .bin whose
`standalone.c` boxes it, has feckless_box_libc in the .bin's build as
well: the component manager makes it a requirement of `main` there too,
and ESP-IDF links every component of a build into the executable. As
soon as the firmware uses stdio or `strerror`, the link stops:

    multiple definition of `stderr'; esp-idf/esp_libc/libesp_libc.a(picolibc_init.c.obj): first defined here
    multiple definition of `strerror'; ... libfeckless_box_libc.a(box_string.c.obj): first defined here

and `stdin`, `stdout`, `fgetc`, `getc`, `fputc`, `putc`. Errant hit it
first, its .bin starting the network (u-errant-0007, which strips the
library from its firmware's link in its own top-level CMakeLists.txt);
Spurious's and Lothesome's link today only because nothing in their
firmware asks for those names.

Now the component does it itself. Its CMakeLists.txt defers a call to the
end of the top-level CMakeLists.txt; there, unless
`feckless_abi_box_elf()` has run in this build (it sets the global
property `FECKLESS_BOX_ELF`), the library's sources are replaced by
`empty.c`. The component stays in the build -- its include directory
with it, so `feckless_box.h` still resolves -- and its archive is one
empty object. An ELF's build is left exactly as it was. The deferred
call's arguments are written out by `cmake_language(EVAL)`, since a
deferred call reads them in the top-level directory, where
`COMPONENT_LIB` is not this component's; a call that finds no target
stops the configure rather than quietly emptying nothing.

*Checked*, ESP-IDF 6.1.1, riscv32-esp-elf 15.2.0, component manager off,
each app given only the feckless components its manifest names, with
the library added to the firmware's requirements as the manager adds it:

- **Errant** at a63eea0 with u-errant-0007's workaround taken out: the
  eight errors reproduce without this patch; with it the .bin links
  (0x1aa100 bytes), its archive holds `empty.c.obj` alone, and no object
  of the library is in the map. The ELF's build passes both checks,
  87 imports, `.text`, `.rodata` and `.data` byte for byte those of the
  build with the workaround in. Errant as pushed, workaround and this
  patch together, also links.
- **Spurious** at a347776, with one file added to its firmware that
  calls `fputc(…, stderr)`, `fprintf(stdout, …)` and `strerror()`: the
  same eight errors without this patch; with it the .bin links.

*Not checked:* a build with the component manager; a board. Errant's
u-errant-0007 can come out once this is on the branch.

### u-feckless-0064 -- a stream buffer on the app's own storage, at any size

Defeatist's first run in a box, as the standalone .bin of its
u-defeatist-0028, booted to

    E (2360) tab5_mp3: no PCM ring; this boot cannot play audio

and everything else came up: the screen, the card, the library, the
resume point, the RTC, the battery. The player makes three PCM rings of
3.5 MB each with `xStreamBufferCreateStatic()` over storage it allocated
itself, in the box; the stores were there (no "could not reserve" line),
but `box_rtos.c`'s `stream_new()` refuses any stream buffer over
`STREAM_MAX`, 1 MB, and so all three.

The cap is for the host's PSRAM: a stream buffer whose storage the host
allocates (`xStreamBufferCreate()`, or a static one whose storage is not
wholly in the box). Since u-feckless-0049 an app's own storage is used in
place when it holds the size in the box, and then costs the host one
control block whatever the size. The cap now applies only when the
storage is the host's.

*Checked:* `make -C components/feckless_box_calls/test`, all passing.
The test's box is now 4 MB (was 64 KB) to hold a 3.5 MB ring: one on
the app's storage is made, carries bytes in place and reports 3.5 MB
less what was sent; the same size on the host's storage, by either
create, and on storage that runs past the box, are refused; 1 MB of the
host's is still made. Without the change the three new checks that
expect a ring fail. `box_rtos.c` compiles for the ESP32-P4. *Not
checked:* Defeatist playing in a box, which wants this on the branch and
its lock moved.

### u-feckless-0065 -- the JPEG engine in a box, and a check-in for long loops

Defeatist's standalone .bin ran its player in a box for an hour and then:

    W (3626000) img_esp: no hardware JPEG engine (ESP_ERR_NOT_SUPPORTED); pictures decode in software
    Guru Meditation Error: Core  1 panic'ed (Interrupt wdt timeout on CPU1).
    MEPC    : 0x4ff03dd0  feckless_umode_trap_entry at umode.S:759 (.Lkresume)

A cover was being decoded in software, in the player's window on core 1,
with interrupts held off there (u-feckless-0017) for longer than the
interrupt watchdog allows; it fired on the first instruction back in
M-mode. Before the watchdog, the same stretch had held off the panel's
interrupts and every other thread of the player on that core -- the
audio writer among them. Two remedies, the first for the common case and
the second for what is left.

**The hardware JPEG decoder, answered** (`feckless_box_calls/src/box_image.c`).
The ABI's image section is exactly ESP-IDF's five calls for the engine and
`feckless_abi_image_v1`; a box now answers all of it where the chip has an
engine (`SOC_JPEG_CODEC_SUPPORTED`). One host engine, made at the app's
first `jpeg_new_decoder_engine()` with a 2 s timeout (under
feckless_umode's 3 s stop) and deleted when the app ends; the app holds a
number, and deleting it only retires the number. `jpeg_alloc_decoder_mem()`
allocates in the box, on the cache's line at the box's address
(`esp_cache_get_line_size_by_addr()`, PSRAM's), rounded to whole lines: the driver refuses an output
buffer that does not start and end on one. `jpeg_decoder_process()` checks
the configuration, the input and the output lie in the box for their whole
length, and hands them to the driver as they are; the engine reads and
writes them by DMA and the driver keeps the cache right. It is unlocked --
the decode waits on the engine, not on the app's other threads -- and
decodes are taken one at a time. `jpeg_decoder_get_info()` reads the
header in place. So a baseline cover is one host call, done by DMA while
the app's thread waits in M-mode with interrupts on.

`feckless_umode`'s box allocator gains `feckless_box_alloc_aligned()`,
first fit with the start on an address boundary (a box's base is only
16-aligned); `feckless_box_alloc()` is it with 16. An aligned allocation
is freed like any other.

**A check-in, for loops that may run long** (`feckless_box_libc`:
`feckless_box_checkin(work)`). A loop that computes without a host call
calls it with a measure of its work; every 16 K of work it makes one host
call, `xTaskGetTickCount()`, and the core takes what was pending -- the
same remedy Spurious's open uses (u-spurious-0002), as a library's.
`feckless_image_handler` calls it from pngle's draw callback (the
inflate and filters run between those) and from the fit's rows, and
defines a weak no-op of its own (`src/image_checkin.c`) for builds without
the box's libc, a launcher's. The strong definition is in `box_heap.c`,
which any app that allocates links, because a linker takes an archive
member for a strong definition only when it is wanted for something else.

Not covered: a progressive JPEG (stb_image, one call with no hook), a
JPEG the engine refuses and TJpgDec decodes (esp_jpeg, likewise), JPEG XL.
Each is still software in the window. Rarer, but an app with long ones
of its own wants `feckless_box_checkin()` in them too.

*Checked:* `make -C components/feckless_box_calls/test`, 315 calls, all
passing: the engine made once with a 2 s timeout whatever was asked, the
handle a number; decoder memory in the box on 128, 1000 bytes asked as
1024, freed by `free()`; refusals for a zero size, pointers outside the
box, a size that does not fit; the header read in place; the decode
handed the app's input and output where they are, refused for a wrong
handle, a bad configuration, an empty input, an output or input running
past the box, a bad length pointer; a driver error passed back with the
length 0; after the delete, the number refused, and the engine deleted
once at the app's end. `boxcalls_names.txt` regenerated, +6.
`feckless_umode`'s test: aligned allocation on a base only 16-aligned,
first fit around it, the hole reused, bad alignments refused.
`feckless_box_libc`'s test: one tick call per 16 K of work, one for a
single large step. `feckless_image_handler`'s tests pass. Defeatist built
against this (its u-defeatist-0029, the ELF requiring the image section):
200 imports, all in the ABI's lists with `feckless_abi_image_v1` and all
answered; the .bin holds the six JPEG handlers; and in the ELF's code the
one `feckless_box_checkin` is box_heap.c's -- add, compare with 0x4000,
zero, a tail call to `xTaskGetTickCount` -- with four call sites from the
image handler. `box_image.c` compiles for the ESP32-P4. *Not checked:* a
board.

### u-feckless-0070 -- feckless_fetch says when more of the part file can be read

`FECKLESS_FETCH_EV_READY`: the callback is told, with `ev->size`, each
time `ready` -- feckless_fetch_live()'s bytes from the start that are on
the card with no gap -- grows: a megabyte at a time (DL_MAP_EVERY), and
once more when the run stops, whole, paused or failed (not on a cancel).
For Defeatist's podcasts: an MP3's seek table built from its frame
headers as the file arrives, so the episode's `.rgcache` has it by the
time the download is done, instead of a 20-30 s scan at the first play.

- Appended to the enum, so the other events keep their values.
- On the writer task, after `wr_out()` lets go of the card, so the
  callback may take it to read; the last on the download's own task once
  the writer has finished. Never two at once, larger each time within a
  run, all before VERIFY. A resumed run starts the count again
  (`s_ready_told` zeroed beside `s_ready`), so its first READY covers
  what the earlier run left.
- While the callback runs the writer waits; the header says to keep it
  to about a megabyte's work. The connections keep reading into the
  queue meanwhile.
- `ev->url` and `ev->path` are NULL: the part file is what may be read.

A `switch` on the event kind without a `default` -- Defeatist's poddl.c
has one -- warns under `-Wswitch` (and fails at `-Werror=all`) until it
names READY; the app's patch that moves to this commit adds the case.

*Tested:* `make run-fetch` and `make run-fetch-tsan` in
feckless_network_handler/test, both passing, no ThreadSanitizer report.
fetchtest records READY apart from the ordered events and checks, in
every case that downloads: each larger than the last, none after VERIFY,
no lease held, `url`/`path` NULL; the 100 KB stream gets exactly one, at
its length; the 20 MB three-stripe download 20, the last at its length,
and before each one the part file's bytes up to it are already the
body's (read under the lease, as a caller would); a pause tells what it
kept, and the resumed run tells again from the start to the end.
wifistore, netlink and redirect tests pass. *Not checked:* a board.

### u-feckless-0071 -- a boxed app on the network: the routes and lwIP's sockets

Defeatist's boxed player had no network at all: its absent.c stood in for
every name of the ABI's network section, since a box answered none. On
the board a cable came up on the launcher's side (192.168.1.125) and the
player could not open a socket on it. This answers the first two layers:
what the routes are, and sockets. The rest of the section -- the radio's
control and policy, esp_netif's handles, the HTTP server and client,
feckless_fetch, feckless_https -- calls back into the app, which a box
cannot yet do, and stays for later.

- **`feckless_box_calls/src/box_net.c`**, where the launcher links
  feckless_network_handler (an empty table without it, or with
  FECKLESS_BOX_NO_NET; `idf_component_optional_requires`), and
  `feckless_abi_network_v1` as data.
- **The routes**: `net_online`, `ethernet_connected`, `ethernet_link`,
  `ethernet_ip`, `wifi_up`, `wifi_connected`, `wifi_ntp_synced`,
  `wifi_sta_ip`, `wifi_sta_ssid`, `wifistore_count`, `net_route_describe`,
  `net_probe`. Read only; strings through the host's stack, cut and
  terminated at the app's room, nothing written past it; `net_probe`'s
  timeout capped at 600 ms so its three waits end inside a box's stop.
- **Sockets**: lwIP's descriptors, the app's alone -- a table of 16, and
  any other number EBADF before lwIP sees it, select()'s sets included;
  closed at `feckless_box_calls_end()`. Every socket non-blocking in
  lwIP; the app's blocking, SO_RCVTIMEO and SO_SNDTIMEO are kept here and
  waited out in 100 ms select() slices, counted down rather than read
  from a clock, ending with EINTR when the app stops -- so no call is
  ever inside lwIP where a stop cannot reach it, and all are unlocked. A
  blocking connect() is the non-blocking one, a wait to be writable and
  SO_ERROR; a blocking send() sends it all or what it could. `close` is
  answered as a socket's: in a box, files are FILEs and FILs. Addresses,
  options and fd_sets copied in and out, a length read once and only the
  room it checked written; data in place, 64 KB a call. `fcntl` takes
  F_GETFL and F_SETFL (O_NONBLOCK the app's own), ENOSYS for the rest, as
  lwIP.
- **getaddrinfo** waits for the lookup unlocked, then allocates the answer
  in the box -- entries, addresses and names in one block -- under the
  app's lock, which **`feckless_umode_app_lock()` / `_unlock()`** (new in
  feckless_umode_load.h) give an unlocked call for that part only.
  `freeaddrinfo` frees only an answer it gave. Eight entries, eight
  answers outstanding.
- `boxcalls_names.txt` regenerated: 36 names.

*Tested:* feckless_box_calls' `make run` -- box_calls_test with real
loopback sockets standing in for lwIP's (fake_net.c): a socket not the
app's refused; a listener, a blocking connect and accept; lwIP's side
non-blocking while the app's view is blocking; data both ways in place; a
250 ms SO_RCVTIMEO giving up at 250 ms; O_NONBLOCK and MSG_DONTWAIT at
once; the stop ending a wait with no timeout in EINTR; select ready,
refused for a fd not the app's, timing out with its sets cleared, polling,
EINVAL past FD_SETSIZE; getsockopt and getpeername writing nothing past a
short room; EFAULT and EMSGSIZE at the bounds; a 60000-byte blocking send
whole; UDP sendto and recvfrom; close then EBADF; the seventeenth socket
EMFILE; getaddrinfo's answer in the box under the lock and freeaddrinfo
once only; the routes' copies; net_probe's cap; the end closing what was
left. `nonet` compiles the empty table. box_storage_test, feckless_umode's
and feckless_box_libc's tests and feckless_abi's cmake tests pass.
box_net.c also compiled with -Wall -Wextra -Werror against esp-lwip's and
ESP-IDF's lwIP port headers and feckless_network_handler's own: clean.
*Not checked:* a launcher build; the board.

### u-feckless-0072 -- the card's lease is never waited for under the app's lock

Defeatist's boxed player froze on the board twice, at about 13.5 s and
14.0 s: touch dead, its log silent, the episode playing on until the ring
ran dry -- only the audio writer still running, the one thread whose calls
are all unlocked. Both times during its media reindex with an episode
open. A lock-order inversion between the app's lock (every locked call
runs under it) and the card's lease (storage_io_acquire()):

- thread A takes the lease with the `storage_io_acquire` call and holds it
  across calls, as an app's sidecar write does -- then `fopen`, a locked
  call, waits for the app's lock;
- thread B is in `storage_io_fread` or `storage_io_read_at`, locked calls
  that take the lease inside the storage handler -- waiting for A's lease
  while holding the app's lock.

Every thread then stops at its next locked call. The `storage_io_acquire`
call itself had the same shape: it waited for the lease under the lock.

- **`lease_wait()`** in box_storage.c: lets go of the app's lock
  (`feckless_umode_app_unlock()`, u-feckless-0071), takes the lease, takes
  the lock back -- lease, then lock, the one order every holder now has.
  `storage_io_acquire`, `storage_io_fread` and `storage_io_read_at` all
  wait through it.
- **The reads lease each 8 KB slice themselves** and `fread()` under both,
  rather than calling storage_io_fread() and storage_io_read_at(), whose
  own lease would nest inside the box's -- logging "nested acquire" for
  every read. The file is looked up again by its number after every wait
  (another of the app's threads may have closed it: the read ends there),
  and the staging buffer is touched only with both held. read_at seeks in
  a lease of its own, as storage_io_read_at() does, and keeps its
  LONG_MAX refusal.
- **`storage_io_count(cls, bytes)`**, new in feckless_storage_handler: a
  reader under its own lease counts its bytes into the class's stats as
  storage_io_fread() counts its own, so an app's `tab5_io` lines still
  show them. Lease counts and hold times come from the acquires as
  before.
- A boxed app that holds the lease and then calls `storage_io_fread` gets
  the storage handler's nested-acquire warning, as it would unboxed.

*Tested:* new `leaselock_test` (`make run-leaselock`, in `make run`):
real threads, a real lease (fake_storage.c with FAKE_REAL_LOCKS: one
owner, nested by the same thread, the others waiting, and
storage_io_fread() leasing each read as the real one does), a real
recursive app lock, and a dispatcher taking it for every locked call.
Thread A holds the lease across a `fopen`; thread B reads 40000 bytes
with `storage_io_fread`, then with `storage_io_read_at`. Before this
change both cases deadlock -- reported after 5 s as "thread A stuck
(holds the lease, wants the app's lock), thread B stuck (holds the app's
lock, wants the lease)" -- and after it both read every byte right, B
having waited for the lease, and storage_io_count() having counted them.
box_calls_test, box_storage_test (its storage_io checks now on the
class and bytes storage_io_count() is given and the lease given back),
nofastseek, nocodec, nocamera, nonet, and feckless_storage_handler's
listtest pass. *Not checked:* the board.

### u-feckless-0073 -- a boxed app's HTTP client: esp_http_client by number

Defeatist's boxed player streams radio, fetches podcast feeds and searches
radio-browser through esp_http_client, and its absent.c answered every one
of those calls with a failure. **box_http.c** answers the network
section's esp_http_client names with the launcher's own client, over the
routes box_net.c (u-feckless-0071) already answers:

- **`esp_http_client_init`** copies what it can stand behind out of the
  app's config into the launcher -- the URL, host, path, query, user
  agent, credentials, common name, a server certificate (PEM string or
  `cert_len` DER bytes), the scalars -- and gives the app a number,
  `"HTT\0"` + slot, six at once. `buffer_size` and `buffer_size_tx` are
  capped at 16 KB. `crt_bundle_attach` set means the launcher's
  `esp_crt_bundle_attach`, whatever address the app gave. A config asking
  for a client certificate or key, an interface, async, ALPN, the DS or
  ECDSA peripheral or a custom transport is refused with a line naming
  it. (Any field not copied reaches the client zeroed -- u-feckless-0074.)
- **The event handler is never called**: it is the app's code, and the box
  does not call back into its app. The headers it would have been shown
  are read afterwards with **`esp_http_client_get_response_header`**, new
  in sections/network.txt; it needs
  `CONFIG_ESP_HTTP_CLIENT_SAVE_RESPONSE_HEADERS`, which
  feckless_abi_network now requires (without it the box answers
  `ESP_ERR_NOT_SUPPORTED`). `perform()` is answered, but since its body
  goes to events it is for a request whose answer is its status.
- **Strings handed back** (`get_header`, `get_response_header`) are copied
  into one 2 KB buffer per number, allocated in the box at init, good
  until the next such call on that number. `set_post_field`'s data is
  copied too (up to 16 KB), since the client keeps only the pointer.
  `get_url` copies into the app's buffer.
- **open, write, fetch_headers, read, perform, close and cleanup are
  unlocked** (they wait in lwIP for the app's `timeout_ms`, which may be
  longer than FECKLESS_UMODE_STOP_WAIT_MS). While any of them is in
  flight a 100 ms esp_timer watches for the app's stop, and when it comes
  shuts down the socket of every request in flight
  (`esp_http_client_get_socket()`, `lwip_shutdown()`), so the waits end
  inside the stop's 3 s. A DNS lookup inside open cannot be ended that
  way. New calls on any number are refused while the app stops.
- `cleanup` or `close` on a number that another of the app's threads is
  using shuts its socket down and waits (up to 3 s) for that call to come
  back, so the host never frees a client under a call; `cleanup` frees
  the box buffer under the app's lock. The app's end
  (`feckless_box_calls_end()`) cleans up what it left, before its sockets.
- `read` and `write` work in place in the box, at most 64 KB a call: a
  longer one is a short read or write, as the client may give anyway,
  and only the part moved is checked against the box (Defeatist asks for
  what is left of a 512 KB picture buffer).
- `fetch_headers` and `get_content_length` return 64 bits
  (`feckless_umode_ret64`). Calling `esp_crt_bundle_attach` directly
  answers `ESP_ERR_NOT_SUPPORTED`: there is no TLS config of the
  launcher's to hand it.

Built where box_net.c is and the launcher links esp_http_client
(`idf_component_optional_requires(esp_http_client mbedtls)`); without the
certificate bundle a config asking for it is refused.

*Tested:* box_calls_test's `test_http`, against fake_http.c (a client over
a socketpair): the config's strings land outside the box and stay put when
the app changes its copy, the handler and user data are dropped, the
bundle is the launcher's, the refused configs leave no client behind,
headers come back in the box buffer (truncated at 2047), the 64-bit
returns, reads in place, shortened past 64 KB and out of bounds, the post
field kept, the stop
arriving during a read shutting the socket down (recv returns at once),
calls refused while stopping and on numbers not given, six at once,
cleanup under the app's lock, and the app's end cleaning up the rest.
`make nonet` also builds box_http.c without the network. Also built
against ESP-IDF 6.1's own esp_http_client.h with HTTPS and DS on. *Not checked:* the board.

### u-feckless-0074 -- box_http.c builds on ESP-IDF 6.1 as shipped

0073 refused a config with `ciphersuites_list` or `groups_list` set, and
was compiled against an ESP-IDF tree newer than the one Defeatist builds
with (v6.1-829), whose esp_http_client_config_t has neither field: the
launcher's build failed on both lines. The two checks are gone. Nothing
is lost: init builds the client's config from a zeroed struct and copies
only the fields it lists, so those arrays, had the app set them, would
reach the client as NULL -- its default suites and groups -- as every
other field it does not copy does (event_handler, user_data).

*Checked:* box_calls_test, box_storage_test and nonet pass. *Not checked:*
the board's build; the error was in no other line of box_http.c in the
log given.

### u-feckless-0075 -- callbacks into a boxed app

A box never calls into its app from a host task: the app's code runs in
windows on the app's own threads. But an HTTP server calls its handlers,
its `open_fn` and its queued work; HID calls a report callback;
feckless_fetch calls progress and done. Defeatist's remote control is all
of those, so this is the mechanism its server (u-feckless-0076) and the
others after it will use.

- **In the app, `feckless_box_libc`'s src/box_upcall.c** has a loop and a
  constructor. Before app_main, the constructor makes one host call,
  `feckless_box_upcall_loop_is(loop)`, and nothing else runs. The loop asks
  `feckless_box_upcall_next(&u, last answer)` for a call
  (`{fn, a[4]}`), makes it as the app's own code, and hands back what it
  returned with its next ask; 0 from the ask ends the thread. box_heap.c
  refers to the loop, so every ELF that allocates links it (a linker takes
  an archive member only for a name something wants; the constructor is
  wanted by none). `feckless_box_upcall_loop` is in inapp.txt, the two
  host calls in sections/box.txt.
- **In the launcher, `feckless_box_calls`' src/box_upcall.c.**
  - `box_upcall_start(w, stack, prio)`, from a host call on the app's
    thread under its lock, spawns the loop's thread once, on the caller's
    core.
  - `box_upcall(fn, args, &ret)`, from any host task holding no lock of the
    app's, posts the call and waits for its own answer. It waits however
    long the app's function takes, and is let go within 100 ms, with
    ESP_ERR_INVALID_STATE, when the app stops. Callers take turns, so
    callbacks run one at a time in the order asked for.
  - Asking from the loop's own thread (a callback whose host call wants
    another callback) would never be answered; it is refused and logged.
  - `next()` is unlocked and waits in 100 ms slices; when the app stops it
    answers 0.
  - The app's end resets it all for the next app.
- **The rule for what uses it:** a host call that waits for something that
  waits for a callback (httpd_stop, say) must be UNLOCKED, since the
  app's function may need the app's lock.
- **`FECKLESS_UMODE_MAX_THREADS` is 12** (was 8): the player runs seven
  threads of its own, and the loop is one more. The host tests now take
  the main thread's id from `FECKLESS_UMODE_MAIN_THREAD`, not 9.

**Compatibility:** an ELF built with this library imports the two new
names, so a launcher from before this patch refuses to load it, naming
the import. An ELF from before runs on this launcher; it has no loop, and
anything that needs callbacks fails with a line saying so.

*Tested:* upcall_test, new, is built with real threads (FAKE_REAL_LOCKS,
and FAKE_REAL_SEMS, new in fake_rtos.c: binary semaphores that wait and
one real lock for critical sections). One thread plays the app's loop;
others play host tasks. It checks:
- nothing runs before the app announces its loop, or with a loop outside
  its box;
- one spawn, with the stack, priority and core asked for;
- 600 callbacks from three host tasks at once, each getting its own
  answers;
- a callback asking for another from the loop's thread is refused, not
  hung;
- a callback making a locked host call while another thread holds the
  lock;
- the stop mid-callback releases the asker after about 100 ms, before
  the callback's 300 ms are up, and the loop then ends;
- the app's end resets everything.

libc48_test checks the constructor announces the loop before main, and
that the loop ends on 0. box_calls_test, box_storage_test, leaselock_test,
feckless_umode's tests and the ABI tests pass. The in-app file was
compiled for rv32imac with clang: one `.init_array` entry. *Not checked:*
the board.

### u-feckless-0076 -- esp_netif's interfaces for a boxed app, as numbers

Defeatist's remote only lets in browsers on the player's own network. It
checks the peer against the interface the connection came in on:
`esp_netif_find_if(peer_match, &f)`, whose predicate reads that
interface's IPv4 address and mask, or its IPv6 addresses. The box
answered none of it, so the stand-in found no interface, and every peer
would have been refused.

- **An interface is a number in the app's hands** (`"NIF\0"` + slot, up
  to 8), the same number for the same interface while it lasts.
  - The box never hands out a pointer. Every call finds the interface
    again inside the launcher's `esp_netif_find_if()`, which holds the
    list, and reads it there.
  - A USB dongle pulled out leaves a number that answers
    ESP_ERR_INVALID_ARG (or 0 addresses), not a freed netif.
  - A new interface gets a slot never used before a dead one's, so the
    old number keeps meaning nothing while there is room. A returning
    interface gets its own number back.
- **`esp_netif_find_if()` is the app's own**, in `feckless_box_libc`
  (src/box_netif.c; inapp.txt). Its predicate is the app's code, so it is
  called in the app for each number `feckless_box_netif_next(prev)` gives
  (new in sections/box.txt). No callback, and it works from the callback
  loop's own thread too, where Defeatist's `open_fn` and handlers run
  (u-feckless-0075, 0077). The list is read afresh at each step, not held
  for the whole search: an interface that comes or goes mid-search is
  seen or missed, as it would be a moment either side.
- **Answered**, in box_netif.c: `esp_netif_get_ip_info`,
  `esp_netif_get_all_ip6` (up to `LWIP_IPV6_NUM_ADDRESSES`, into the
  app's array) and `esp_netif_get_handle_from_ifkey`. The DHCP server and
  the DNS setters change interfaces the launcher owns, and stay
  unanswered.

*Tested:* box_calls_test's `test_netif`, against an interface list in
fake_net.c:
- the numbers are stable;
- the app's find_if loop with a predicate that matches, and one that
  doesn't;
- IPv4 info and IPv6 addresses, out-of-box pointers, a number never
  given, lookup by key;
- a dongle pulled out (its number answers nothing; next() after it ends),
  a new interface getting an unused slot, the old one back with its
  number;
- the app's end.

The in-app file was compiled for rv32imac with clang; `make nonet` builds
box_netif.c without the network. *Not checked:* the board, or against
ESP-IDF's own esp_netif.h, which this tree doesn't have (the calls used
are `esp_netif_find_if`, `get_ip_info`, `get_all_ip6` and `get_ifkey`).

### u-feckless-0077 -- a boxed app's HTTP server: esp_http_server, WebSockets, feckless_https

Defeatist's remote control is an HTTPS server on port 443, a redirecting
one on port 80, twenty handlers, a WebSocket, an `open_fn` that judges
each peer, and work queued to push state to the page. **box_httpd.c**
answers all of sections/network.txt's esp_http_server and feckless_https
names.

- **The server is the launcher's**: its task, its sockets, its TLS (the
  certificate stays the launcher's, 8073). The app holds a number for it
  (`"HSV\0"` + slot, three at once).
  - `httpd_start` and `feckless_https_start` copy the app's
    `httpd_config_t`.
  - They refuse binding to an interface, a transport context, or a
    `uri_match_fn` of the app's own (which would be one callback per
    handler per request).
  - The app's `global_user_ctx` is not kept, because the launcher's is how
    the callbacks find their server.
- **Callbacks go through u-feckless-0075's loop.** URI handlers, WebSocket
  frames, `open_fn`, `close_fn` and queued work are the app's code. The
  server's task asks the loop to run each one and waits for it.
  - The first start spawns the loop with the server's stack (at least
    12 KB) and priority.
  - Handlers run one at a time, as on httpd's one task.
  - `close_fn` is the app's to run, but the socket isn't one the box gave
    the app, so the launcher closes it afterwards, as IDF asks of a
    `close_fn`.
- **Recognised by stub** (`feckless_umode_app_where()`):
  - a handler that is the app's stub for `feckless_https_redirect` becomes
    the launcher's function itself, with no callback, so port 80 never
    wakes the app;
  - a `uri_match_fn` that is `httpd_uri_match_wildcard`'s, likewise.
- **A request reaches the app as one `httpd_req_t` per server, in its
  box.**
  - It is filled for each request with handle (the number), method, uri,
    `content_len` and the app's own `user_ctx`.
  - Calls that take a request match it by address to the one the
    launcher holds. Once the handler returns, the address answers
    ESP_ERR_INVALID_ARG.
  - `sess_ctx` is NULL each time and not kept; `aux` is not the app's.
- **Strings and data.**
  - Strings the server holds until the response goes (status, type,
    headers) are copied and freed when the handler returns.
  - Bodies, chunks, `req_recv` and WebSocket payloads are read and
    written in place, checked against the box, at most 64 KB a call.
  - Headers, queries and cookies go into the app's buffers.
  - `httpd_get_client_list` copies out; `httpd_query_key_value` and
    `httpd_uri_match_wildcard` work on the app's strings.
- **Waiting.**
  - The calls that send or receive are unlocked, and so are `httpd_stop`
    and `feckless_https_stop`: they wait for the server's task, which may
    be waiting for a callback that needs the app's lock.
  - While any socket call is in flight, a 100 ms timer watches for the
    app's stop and shuts its sockets down.
  - A handler abandoned to the stop doesn't get its request freed under
    a call: the server's task shuts the socket down and waits for that
    call to return first.
- **box_net.c**: `getsockname`/`getpeername` also accept a session socket
  of one of the app's servers (`box_httpd_lends()`). The remote judges a
  peer by both ends' addresses, with u-feckless-0076's interfaces.
- The app's end stops its servers before its sockets are closed.

*Tested:* httpd_test, new, is end to end with real threads. The app's main
thread and callback loop make host calls on their own windows; this file
plays httpd's task against fake_httpd.c. As in IDF, the fake keeps the
status, type and header pointers until the response is sent, so a copy
freed early would be a use-after-free under ASan. It checks:
- no server before the loop is announced;
- the refused configs;
- the TLS server's config, with trampolines, the wildcard matcher
  recognised and the context replaced;
- handlers with an out-of-box function, or a number never given, are
  refused;
- `open_fn` judging the peer with `getpeername` on the server's socket;
- a page whose status, type and header buffers the app overwrites before
  sending;
- the request refused once its handler returned;
- a post: body, Origin, a cookie, the socket, chunks;
- a query and an error reply;
- a WebSocket handshake and a frame (asking the length, then the payload;
  more room than the box refused);
- queued work sending to every WebSocket;
- the fingerprint, and an open the app refuses by asking for the close;
- port 80's redirect answered with no callback, then that server stopped;
- the `close_fn`;
- the stop while a handler blocks in `httpd_req_recv`: its socket is shut
  down, the call returns 0, then the server's task is let go and the loop
  ends;
- the app's end.

box_calls_test, box_storage_test, upcall_test and leaselock_test pass,
`make nonet` builds box_httpd.c without the network, and box_httpd.c was
built against ESP-IDF 6.1's own esp_http_server.h. *Not checked:* the
board.

### u-feckless-0078 -- the crypto section's hash for a boxed app

Defeatist's remote keeps a SHA-256 of each browser it allowed, and hashes
the token a browser presents to compare (approve.c). In a box the stand-in
hash failed, so no browser could ever be allowed: the remote would serve
its pairing page and refuse the rest. **box_crypto.c** answers the crypto
section:
- `psa_hash_compute` (any algorithm PSA hashes) reads the input in place
  in the box (at most 64 KB), and writes the digest into the app's buffer
  and its length through the app's `size_t`. A buffer too small is PSA's
  own error, with the length 0.
- `psa_crypto_init`.
- The section's two marks, `feckless_abi_crypto_v2` and
  `feckless_abi_crypto_mbedtls4`, as data, as box_net.c answers the
  network's.

Nothing else of PSA is answered.

*Tested:* box_calls_test's `test_crypto`, against a stand-in digest in
fake_net.c: the bytes in and out, a buffer too small, an input or length
pointer out of the box, an input over 64 KB, and both marks as data (the
table's data count is now 16). `make nonet` builds it with
FECKLESS_BOX_NO_CRYPTO. *Not checked:* the board, or against mbedTLS's own
psa/crypto.h, which this tree doesn't have.

### u-feckless-0079 -- box_httpd.c builds with -Werror=stringop-truncation

The board's build stopped at `strncpy((char *)p->uri, req->uri,
sizeof p->uri - 1)` in `on_request()`. GCC sees two `uri` arrays of the
same size (`CONFIG_HTTPD_MAX_URI_LEN + 1`) and warns that the copy may
truncate, and the project builds with warnings as errors.

The fix is a `memcpy` of `strnlen()` bytes: the proxy is zeroed just
before, so it always ends in a NUL. A handler's stored path
(box_httpd.c) and the interface key (box_netif.c) used the same
strncpy-then-terminate pattern, and now copy the same way. Nothing else
changes.

*Checked:* box_calls_test, httpd_test, upcall_test, leaselock_test and
box_storage_test pass. All five files compile at -O2 -Werror, and
box_httpd.c also against ESP-IDF 6.1's esp_http_server.h. The host's GCC
did not reproduce the board's warning, so the board's build is the check
that matters.

### u-feckless-0080 -- stopping a boxed app's server no longer frees the launcher's slot

On the board, turning remote control off ended in
`assert failed: heap_caps_free ... "free() target pointer is outside heap areas"`,
from `httpd_stop()` inside box_httpd.c's `stop()`.
- **Cause:** box_httpd.c gives httpd its own `global_user_ctx` (the
  server's slot in `s_srv`, which is how the callbacks find their server),
  and it set `global_user_ctx_free_fn` to NULL. But `httpd_stop()` frees
  the context with that function, or with `free()` when there is none. So
  it called `free()` on a static array.
- **Fix:** the free function is now `keep_srv()`, which does nothing.

fake_httpd.c's `httpd_stop()` now does what IDF's does with the context,
which reproduced the crash under ASan (a bad free, from httpd_test
stopping its port-80 server) before the fix. httpd_test also checks that
the config handed to httpd has a free function.

*Checked:* box_calls_test, httpd_test, upcall_test, leaselock_test and
box_storage_test pass. *Not checked:* the board: remote control off, then
on again.

### u-feckless-0081 -- feckless_fetch for a boxed app: podcast downloads

The boxed Defeatist searched Podcast Index and listed episodes, but
"Download to microSD" said `not started: no network in a box`, from
absent.c's stand-in. **box_fetch.c** answers sections/network.txt's
`feckless_fetch_*` names with the launcher's own downloader: its tasks,
the writer's lease on the card, the part files and their maps.

- **`feckless_fetch_start`** copies the app's options (url, path, part,
  user agent, connections, split, https_only, id) into the launcher.
  - If the app gave a callback, the launcher's own takes its place. Each
    event is copied into one block in the app's box: the event, the url
    and Content-Type it names, the part file, and a path buffer the app
    may rewrite. The callback loop (u-feckless-0075) runs the app's
    callback on it while the download's task waits.
  - A HEADERS callback's new path, written into the buffer or pointed
    elsewhere in the block, is copied back.
  - The block is allocated once, on the first start with a callback, and
    goes with the box.
  - A start refused because one is running leaves the running
    download's callback as it was.
  - The app's lock is let go around the real start: START comes at once
    on the download's task, and its callback may need the lock.
- **CANCELLED of a paused or failed download** is delivered on the task
  that called `feckless_fetch_cancel()`. That may be the callback loop
  itself, since Defeatist's remote cancels from an HTTP handler, and a
  callback asked for from the loop's own task could never run. That one
  event is handed to a short launcher task and delivered a moment later
  (`box_upcall_on_loop()`, new); its return was ignored anyway.
- **When the app stops mid-callback**, the event counts as answered yes,
  so a VERIFY the app never got to judge doesn't throw away a whole file.
  At the app's end, a download it started is paused (its part file kept,
  to resume at the next start) and no callback is made.
- **Locking:** only start is locked. pause, cancel, state, why, live,
  part and discard are unlocked: discard, part and live touch the card,
  whose lease an app thread may hold while waiting for the app's lock
  (u-feckless-0072). state and live return their 64-bit numbers through
  the app's pointers.
- **Tests:** the test Makefile now also searches
  feckless_network_handler/include, after the fakes, so the box is tested
  against the real feckless_fetch.h. The fake RTOS, with FAKE_REAL_SEMS,
  gives `xTaskCreatePinnedToCore` a real thread.

*Tested:* httpd_test's download section, with real threads, against
fake_fetch.c. It checks:
- the options copied out of the box, and the callback and arg replaced;
- a second start refused, with `why`;
- a string outside the box refused;
- START, HEADERS (url and type seen, the new path copied back), READY,
  VERIFY refused and then accepted, and DONE, each through the app's
  callback on the loop, with its arg and id;
- the state's 64-bit numbers, gen, and the path cut to the app's room,
  and pointers outside the box refused;
- live, part and discard;
- a pause, then a cancel from a handler running on the loop, whose
  CANCELLED arrives a moment later from another task;
- the app's end pausing a running download.

The other host tests and the ABI tests pass. *Not checked:* the board.

### u-feckless-0082 -- a boxed app's host stacks in PSRAM; the launcher's internal RAM visible to it

Defeatist's first boxed podcast download finished, but with the
launcher's internal heap at `min 52` bytes. The AES engine kept failing
for want of DMA descriptors (`esp-aes: Failed to allocate memory for the
array of DMA descriptors`), and each segment was retried. The trusted
build had about 96 KB free during the same download (Defeatist's 8035
note). Most of the difference was the box's own: every app thread runs on
a host task with an 8 KB internal stack, and app_main's has 16 KB. With
nine threads that is 88 KB, while the threads' own stacks sit in PSRAM in
the box.

- **feckless_umode**: `CONFIG_FECKLESS_UMODE_HOST_STACK_PSRAM` (default y;
  needs SPIRAM and FREERTOS_TASK_CREATE_ALLOW_EXT_MEM). The threads' host
  tasks and `box_main` are made with `xTaskCreatePinnedToCoreWithCaps()`
  in PSRAM and end with `vTaskDeleteWithCaps(NULL)`.
- **Flash.** A task with a PSRAM stack must never touch flash itself: a
  flash operation turns the cache off, PSRAM with it, and ESP-IDF asserts.
  Two kinds of host call reach flash:
  - NVS, reads as well as writes, since both are flash operations;
  - `feckless_https_start()`, which reads the device's certificate from
    NVS, or the first time makes one and keeps it there.

  Both now run on **box_flash.c**'s one task: an internal 8 KB stack,
  made when the table is first built, which runs each piece of work while
  the caller waits, one at a time. box_nvs.c's calls are wrapped whole
  (`FLASH_WRAP`/`FLASHU`; `nvsh_ready` only reads a flag), and
  box_httpd.c hands its start to it. Without the option, the work runs
  where it is asked, as before. I found nothing else the box answers
  that reaches flash:
  - FatFs is on the card or USB;
  - the certificate bundle and app description are read through the
    cache;
  - `wifistore_count` is a cached number;
  - `feckless_https_fingerprint` is a cached string.

  A path I missed would show as ESP-IDF's cache-disabled stack assert,
  not as corruption.
- **`feckless_box_host_heap(caps, stats *)`**, new in sections/box.txt,
  answers with the launcher's own `heap_caps_get_info()`.
  feckless_box_libc's `heap_caps_get_free_size`, `_minimum_free_size`,
  `_largest_free_block`, `_total_size`, `_get_info` and
  `_print_heap_info` use it when asked about internal or DMA-capable
  memory (and not PSRAM). Everything else is still the box's heap. Before
  this, Defeatist's heap map read 10 MB of "internal free", the box's
  PSRAM, while the launcher's was gone. The printout now names which heap
  it is.

*Tested:*
- httpd_test is now built with the option on. An NVS write and the TLS
  server's start run on a thread other than the caller's, and an NVS read
  brings its answer back to the caller.
- box_calls_test's `test_host_heap` checks the call, the caps passed
  through, and a pointer outside the box.
- libc48_test checks internal and DMA queries going to the launcher, and
  plain or PSRAM queries going to the box.
- The other host tests and the ABI tests pass.

*Not checked:* the board; umode_load.c isn't in the host tests. Look for
the heap map's internal line showing the launcher's real figure, and
feckless_fetch's `internal free` during a download in the tens of KB
rather than hundreds of bytes.

### u-feckless-0083 -- the radio's control for a boxed app: Wi-Fi and NTP

Defeatist in a box ran on a cable only. Its scan, join, saved networks
and the Wi-Fi and NTP switches were stand-ins (its `absent.c`), because
the radio's control asks the app's policy through
`feckless_net_set_hooks()`, and the launcher's network calls those hooks
from its own tasks: the worker, the event loop, and lwIP's SNTP callback.
A box never runs app code there.

- **box_wifi.c** (feckless_box_calls), in the network section:
  - `wifi_scan_list`: at most 64 networks, copied out.
  - `wifi_join`: its timeout capped at 60 s.
  - `wifi_psk` and `wifistore_save`: on the flash task (u-feckless-0082).
  - `esp_wifi_get_mac`.
  - Two new box-section calls, `feckless_box_net_hooks` and
    `feckless_box_wifi_apply`.
- **The hooks never wait for the app.** A synchronous callback could
  deadlock two ways:
  - an app thread holding a lock of its own calls
    `wifi_apply_settings()`, whose `wifi_enabled()` then waits for the
    callback loop, which needs that lock;
  - the SNTP callback, on lwIP's thread, waits for an app that is itself
    in a socket call waiting for lwIP's thread.

  So:
  - **The yes/no hooks are answers.** feckless_box_libc's new box_wifi.c
    is the app's `feckless_net_set_hooks()`, `wifi_apply_settings()`,
    `wifi_request_apply()` and `wifi_request_restart()`. Each asks
    `wifi_enabled`, `ntp_enabled` and `portal_running` on the calling
    thread, and passes the answers to the host with the request. The
    launcher's hooks, box_wifi.c's, read the answers last given.
  - **heap_note, online and ntp_reply are notes.** They are queued, at
    most 8, and a short launcher task delivers them through the callback
    loop (u-feckless-0075). `ntp_reply` is taken as yes: the clock has
    already moved, and the app's own gate still runs. So
    `wifi_ntp_synced()` can say synced for a reply the app found
    implausible.
  - `portal_stop` is a note too, sent only while the app says its portal
    runs.
  - `usb_register_class` stays the launcher's.
- **At the app's end** the launcher's earlier hooks come back and queued
  notes are dropped. The radio stays as the app left it.
- `wifi_auth_name()` moved into feckless_box_libc too: it returns a host
  string the app couldn't read.
- **Not here:** the setup portal's access point (`wifi_ap_*`) and the
  DHCP server.
- **Can't be cut short:** a scan (behind a join, up to about 30 s) and a
  join. The app's stop waits for them.

*Tested:*
- box_calls_test's `test_wifi` checks:
  - the hooks' answers, and `usb_register_class` kept;
  - each of the three requests reading the answers it was given;
  - the scan's copy and its cap;
  - the join's strings and timeout cap, and a missing secret passed as
    NULL;
  - the PSK, the save and the MAC, with pointers outside the box refused;
  - the launcher's hooks back at the end.
- The fake FreeRTOS gained item queues.
- boxcalls_names.txt was regenerated.
- The ABI tests and feckless_box_libc's tests pass.

*Not checked:*
- Note delivery: the host fake's queues aren't threaded.
- The board.

Look for the player's Wi-Fi switch bringing the radio up, a join, and
`NTP sync:` in the log, all in a box.

### u-feckless-0084 -- a hotspot: the access point with WPA2, and in a box

The access point was the setup portal's: open, and up for minutes. An
app's hotspot stays up, so it needs a password.

- **wifi.c:**
  - `wifi_ap_begin_secure(ssid, pass)` is `wifi_ap_begin()` with
    WPA2-PSK when given a password of 8 to 63 characters, with PMF
    offered but not required, for older phones. Without a password it's
    open, as before.
  - `wifi_ap_begin()` now calls it.
  - `wifi_ap_ip()` gives the AP's own address, so an app's servers can
    say where they are. They listen on every interface already.
  - The AP's netif brings its DHCP server, so phones get an address with
    nothing more.
- **box_wifi.c** answers `wifi_ap_begin_secure`, `wifi_ap_begin`,
  `wifi_ap_end`, `wifi_ap_clients` and `wifi_ap_ip`. The password is
  copied and wiped. WIFI_MAX goes to 16.
- **feckless_box_libc's box_wifi.c** gives `wifi_ap_netif()` app-side:
  the box's own number for "WIFI_AP_DEF" (u-feckless-0076) while the AP
  has an address, so the app never holds a host pointer.
- **Still unanswered:** the DHCP server's options and the DNS setters.
  Only the setup portal's captive DNS used them.
- **network.txt** gains `wifi_ap_begin_secure` and `wifi_ap_ip`. Adding
  names is compatible.

*Tested:* box_calls_test checks:
- a short password refused, with nothing started;
- WPA2 with the strings copied;
- the clients count;
- the address copied, and cut to fit a short buffer;
- a pointer outside the box refused;
- the AP ended, with no address and no clients after;
- an open AP;
- a bad password pointer refused.

boxcalls_names.txt was regenerated.

*Not checked:* the board. wifi.c doesn't build on a host.

### u-feckless-0085 -- who is on the access point, and sending one away

For an open hotspot that asks on the app's own screen before a phone may
stay (Defeatist u-defeatist-0050).

- **wifi.c** keeps a table of up to four phones, the AP's
  `max_connection`: each one's MAC and the association id the AP gave
  it, filled from `WIFI_EVENT_AP_STACONNECTED` and
  `WIFI_EVENT_AP_STADISCONNECTED` under a spinlock. It's cleared when
  the AP starts or ends and when the radio stops. Each join and leave is
  logged with its MAC.
  - `wifi_ap_stations()` copies the MACs of the phones on now.
  - `wifi_ap_kick()` sends one away by MAC with
    `esp_wifi_deauth_sta(aid)`. A phone sent away may come straight
    back; whether to send it away again is the app's call.
- **box_wifi.c** answers both: at most 8 MACs copied out, and the MAC
  for a kick copied in.
- **network.txt** gains `wifi_ap_stations` and `wifi_ap_kick`.

*Tested:* box_calls_test checks:
- two phones listed;
- the list cut to fit a smaller buffer;
- an asked-for count of zero;
- a buffer outside the box refused;
- a MAC that isn't on given ESP_ERR_NOT_FOUND;
- a kick reaching the fake with the right MAC;
- a pointer outside the box refused.

boxcalls_names.txt was regenerated, and the ABI tests pass.

*Not checked:* the board, including whether esp_wifi_remote over
ESP-Hosted carries `esp_wifi_deauth_sta`. If it doesn't, the kick logs
"the deauth failed".

### u-feckless-0086 -- a headset's and keyboard's media keys in a box

`hid_init()` and `hid_present()` were the last USB pieces a boxed
Defeatist lacked: "no USB remote support this boot". hid.c calls its
callback on its polling task, which owns the URB and must not block. A
box never runs app code there, and waiting there for the app's callback
loop could stall the port.

- **box_hid.c** answers the app's `hid_init(cb)` by calling `hid_init()`
  with its own callback, once (hid.c registers for good).
  - That callback only queues the button: at most 8, and a full queue
    drops the press.
  - A short launcher task delivers each press, in order, through the
    callback loop (u-feckless-0075) to the app's `cb` by its box
    address.
  - `hid_present()` reads the driver's flag.
- **Ordering** is the trusted build's. `hid_init()` comes before the
  port starts, and in a box the app starts it (box_audio.c's
  `usbhost_start`).
- **At the app's end** its `cb` is forgotten, and presses are dropped
  until the next app's `hid_init()`.

*Tested:* box_calls_test checks a NULL callback refused; an app with no
callback loop refused, with hid.c untouched; and `hid_present()` both
ways. boxcalls_names.txt was regenerated.

*Not checked:* delivery, because the host fake's queues aren't threaded.
Nor the board.

### u-feckless-0087 -- what a boxed app wants done once it has ended

A boxed app can't power the board down or switch the boot partition, so
it ends (`esp_restart()`, answered by ending it). Defeatist's power off
and its Exit to Launcher therefore ended alike. The launcher guessed:
back to M5Launcher whenever one was installed, otherwise power off. A
player started from M5Launcher couldn't power off.

- **`feckless_box_end_wish(wish)`**, in the box section, is how an app
  says what it meant first: power off, the launcher's menu, or itself
  again. Out-of-range values are ignored.
- **`feckless_box_calls_wish()`** is how the launcher reads it after the
  app has ended. It's taken once, and is NONE if the app said nothing.

*Tested:* box_calls_test checks NONE before any wish, a wish taken once,
an out-of-range value ignored, and a second wish taken.

### u-feckless-0088 -- the AP's leases

`wifi_ap_leases()` lists the phones on now, as `wifi_ap_stations()`
does, each with the IPv4 address the AP's DHCP server leased it
(`esp_netif_dhcps_get_clients_by_mac`, network order; 0 for no lease
yet). It's for an app that has allowed a phone onto its hotspot, and so
need not ask about that phone's browser again (Defeatist
u-defeatist-0053). The box answers it, copying at most 8 out.

*Tested:* box_calls_test checks two leases copied, and a buffer outside
the box refused. boxcalls_names.txt was regenerated.

### u-feckless-0089 -- the launcher layer, and the Wi-Fi import, as components

Defeatist carried three things in its own `main/` that are the shim's, not
the player's, and that every standalone app's `.bin` wants the same way:
the launcher-presence decision (8067) and the import of saved Wi-Fi from an
alternate launcher sharing the board (8068). They move here, so "is a
launcher above me, and extract its Wi-Fi if so" is feckless's to answer.

- **`feckless_launcher`**: `feckless_launcher_kind()` / `_present()` /
  `_exit()`, from three partition-table facts
  (`feckless_launcher_decide()`, host-tested in `test/`), and a weak
  `feckless_launcher_before_restart()` a boxed app overrides. This is
  defeatist's `launcherpresence.h` + `launcher.c`, renamed. `app_update`
  and `spi_flash` are PRIV, as the header exposes only an enum: a boxed ELF
  that requires it resolves the esp_ota/esp_partition calls against its own
  `absent.c` fakes, exactly as defeatist's `launcher.c` did when it was in
  the ELF.

- **`feckless_shim_import`**: `feckless_shim_import_launcher_wifi(nvs_ns)`,
  defeatist's `shim_import.c` with its vendored AES-128/base64 and the
  run-time key recovery, unchanged but for the renamed launcher calls.
  Shim-only -- a boxed app never links it. It reads the alternate
  launcher's `config.conf`, recovers the build-time key from that
  launcher's own image, decrypts the owner's passphrases and saves them
  through `wifistore_save()`. Nothing joins a network or is logged.

Both are the owner's own on-device data: the device's own flash, the
owner's own networks, migrated between two firmwares the owner installed.

Defeatist drops its four files and the `launcherpresencetest.c` (this
component's `test/` has it) in its own patch; errant adds the import in
another. Each app that takes these names its new pin(s) in its manifest and
re-resolves its lock.

*Checked:* `make -C components/feckless_launcher/test`, 7 checks passing.
The import `.c` is defeatist's, changed only by the mechanical rename of
the launcher calls (verified by grep). *Not checked:* an ESP-IDF build of
either component (they build only inside an app); the import on a board.
### u-feckless-0090 -- the saved-network store is not keyed to any app

Every firmware on a board shares one saved-network list, and until now
each named the namespace it lived in -- all of them picked "defeatist", so
the shared store was keyed to an app that is only one of its users. The
store's namespace is app-neutral now.

- `WIFISTORE_NS` ("wifistore") is the fixed, shared namespace, and passing
  NULL to `wifistore_init()` uses it. That was already the default; what is
  new is that every firmware is meant to do so rather than name its own.
- `wifistore_migrate_from(old_ns)` moves a list saved under an app's old
  namespace into the current one, once: it copies that namespace's "nets"
  blob in only when this store is still empty, and leaves the source as it
  was. Safe to call every boot. `feckless_net_start` gains `migrate_from_ns`
  and calls it after `wifistore_init`, so an app sets `nvs_ns = NULL` and
  `migrate_from_ns = "defeatist"` and its saved networks follow it to the
  shared store with nothing lost.

The credential blob is the only thing that moves; an app's other keys in
its own namespace stay where they are. The source blob is left in place, so
a board rolled back to an older firmware still finds its networks.

*Checked:* `make -C components/feckless_network_handler/test` (10088
checks). The migration path is `#ifndef WIFISTORE_HOST`, so it is not in
that run. *Not checked:* an ESP-IDF build; the migration on a board.

### u-feckless-0091 -- the migration clears the old credential blob

u-feckless-0090 left the source list in place after moving it to the shared
store, for rollback. The cost is a Wi-Fi passphrase sitting in a namespace
nothing reads any more. `wifistore_migrate_from()` now clears it: after the
moved list is persisted under the new namespace, it erases the source's
"nets" key -- only that key, never the whole namespace, which still holds
the app's own settings (defeatist keeps its own keys under "defeatist").

The erase runs only after a verified persist (`store_write()` returned OK
and something moved), so a write failure keeps the source rather than losing
it. The call stays safe to run every boot: the second finds the source key
gone and the target non-empty, and does nothing. The log gains
`, source cleared`. The trade-off is that a board rolled back to firmware
that read the old namespace finds no saved networks there and asks for them
again -- the networks are not lost, they are in the shared store, but the
old firmware does not look there.

*Checked:* `make -C components/feckless_network_handler/test` (10088
checks). The erase is in the `#ifndef WIFISTORE_HOST` path, so not in that
run. *Not checked:* an ESP-IDF build; the erase on a board.

(Also: the u-feckless-0017 note's "*Still open*" about build-time ABI-name
checking was stale -- u-feckless-0026 closed it; the line now says so.)

### u-feckless-0092 -- a fast raw-write path, and the download writer on it

A standalone probe on a Tab5 settled why writes to the card crawl. An 8 MB
write to a 256 GB A2 card:

    raw f_write, PSRAM buffer          6.98 MB/s
    raw f_write, internal DMA         14.81 MB/s
    raw f_write, internal DMA 128 KB  14.98 MB/s
    stdio fwrite, internal-DMA setvbuf 0.70 MB/s

The card does ~15 MB/s. stdio does 0.70 -- ~20x slower -- with the *same*
internal, DMA-capable buffer that `storage_io_open()` gives a reader.
newlib's buffered write path on this platform does not hand large writes
down to FatFs, so the setvbuf trick that fixes reads does nothing for write
throughput, and the download writer's long-standing ~600 KB/s was exactly
this 0.70. The fix is to stop going through stdio for bulk writes.

- **`storage_write.{h,c}`** (feckless_storage_handler): a buffered writer
  that calls `f_write()` directly from an internal DMA buffer, under the
  `storage_io` lease taken per flush (as the read side takes it per chunk).
  `storage_writer_open/write/pwrite/sync/close`; `pwrite` extends the buffer
  for contiguous offsets and seeks only between stripes. The buffer falls
  back a size, then to PSRAM (still ~10x stdio), rather than failing. 64 KB,
  since 128 KB was no faster.

- **`feckless_fetch`** writes through it now instead of
  `storage_io_open()`/`fseek`/`fwrite`. The writer owns the lease for its own
  f_open/flush/sync/close; `feckless_fetch` keeps the lease only around the
  `.id` metadata write and the rename. The resume, stripe, and identity logic
  is unchanged. The 2 GB `fseek` limit is gone (f_lseek is 64-bit). Every app
  that downloads (podcasts, map tiles) gets this with no change of its own.

This is only for bulk writers. Small or latency-insensitive writes
(settings, a waypoint, a log line) stay on `fopen`, and the recorder's
~90 KB/s FLAC trickle is already well under the stdio ceiling. Other bulk
local writers -- media copy, tile cache, dictionary build -- can move to
`storage_writer_*` next.

*Checked:* `make -C components/feckless_network_handler/test` -- fetchtest's
full suite (resume, stripes, cancel, pause, mid-way failure, rename) passes
with a host `storage_writer` fake, and under ThreadSanitizer; `storage_write.c`
syntax-checks against stubs; wifistore's 10088 checks still pass. *Not
checked:* an ESP-IDF build; the speed on a board (the probe measured the
primitive, not this wrapper).

### u-feckless-0093 -- the writer's FatFs path is sized to the path, not 64

u-feckless-0092's `storage_writer_open()` built the FatFs path into a 64-byte
stack buffer, so a real download path --

    /sd/Podcasts/.partial/WILDsound_ The Film Podcast/2026-11-29 EP. 1903_ ... .part

-- was rejected "path too long" and the download could not open its file. The
buffer is now malloc'd to `strlen(path) + 16`, so there is no cap of our own:
FatFs sets no total-path maximum (it parses one component at a time), so the
longest path the caller can name opens. Freed after `f_open` copies it.

*Checked:* syntax against stubs; the network suite still passes. *Not
checked:* an ESP-IDF build; a board -- but this is the line the log caught.

### u-feckless-0094 -- say when USB configuration selection is compiled out

`enum_filter` -- and so `usbhost_set_config_select()`, which `feckless_net`
uses to put a Realtek RTL8152/8153 into its CDC-ECM configuration (ethcfg.h)
-- is behind `CONFIG_USB_HOST_ENABLE_ENUM_FILTER_CALLBACK`. A component cannot
set that option, so each project's sdkconfig must; when it does not, the
filter is compiled out silently and the adapter is left in configuration 1,
where it speaks only Realtek's vendor protocol and the ECM driver reports
`No ECM interface found ... ignore it`. That was an mDNS probe (and errant,
and lothesome) built without the option: the dongle never came up, with no
hint why.

`usbhost` now logs, at install, when the option is off:

    USB configuration selection OFF: set CONFIG_USB_HOST_ENABLE_ENUM_FILTER_CALLBACK=y,
    or a multi-config adapter (RTL8152/8153) stays in its vendor configuration

so the missing option shows up in the same boot log as the failed
enumeration. defeatist, avoidant and jinxed already set it; errant adds it in
u-errant-0015. An app with no USB Ethernet can leave it off and ignore the
line.

*Checked:* the message is `#ifndef` the same option the filter is `#ifdef`,
so it prints exactly when the filter is absent. *Not checked:* an ESP-IDF
build.

### u-feckless-0095 -- mDNS answers over the USB Ethernet cable, not just Wi-Fi

8005 started an mDNS responder for the certificate's `<name>.local`, but only
the station answered: the IDF's `mdns` registers the Wi-Fi station and its
other predefined interfaces by itself (`CONFIG_MDNS_PREDEF_NETIF_STA`), and
the USB Ethernet netifs have their own keys (`asix`, `ecm` -- ethernet.c's
`attach()`), not `ETH_DEF`, so the responder never answered on the cable. The
redirect sends a browser to `<name>.local`; over the wire that name resolved
only where the network's own DNS already knew it. 8005 named this "a patch of
its own, not guessed at here" -- the mdns-probe (standalone, delivered) then
confirmed on hardware that registering a cable netif with
`mdns_register_netif()` + `mdns_netif_action(ENABLE_IP4|ANNOUNCE_IP4)` makes
it answer: both an ASIX adapter and an RTL8152 came up, each printed
`registered ... with mDNS`.

So feckless_https keeps a small set of cable netifs (`CABLE_MAX` 4; there are
two) and two launcher-side calls, `feckless_https_mdns_add_netif()` and
`_remove_netif()`. ethernet.c calls add on `IP_EVENT_ETH_GOT_IP` and remove
on `IP_EVENT_ETH_LOST_IP` -- which fires on a lost lease and on the adapter
being pulled -- so a netif is advertised exactly while it has an address, and
a resolver is never handed an address that has gone (the probe, which never
unregistered, left the pulled adapter's dead IP advertised; this does not).
Registration needs `mdns_init()` to have run, which only the first
`feckless_https_start()` does, so a lease that arrives earlier is held
(`reg=false`) and registered when the responder comes up; adds and removes
are idempotent and order-free, under the identity's existing lock. An app
that never starts a server holds the netifs and registers nothing, harmless.

The header's 8004 note (the cable "is not registered") is corrected, and the
new calls are documented there as launcher-only, not in the ABI (a boxed app
does not touch mDNS).

*Checked:* feckless_https.c recompiled at `-O2 -Wall -Wextra -Werror` against
stub IDF headers (`mdns_unregister_netif`, `mdns_register_netif`,
`mdns_netif_action` the signatures the mdns component has); ethernet.c's two
new call sites type-check (`esp_netif_t *` into the header's opaque
`struct esp_netif_obj *`); the header parses as C++; the component's host
tests still pass (wifistore 10088, netlink 46, redirect 54, fetch). *Not
checked:* an ESP-IDF build, or that `<name>.local` resolves over the cable
from another machine (`avahi-resolve -n feckless-xxxxxx.local` while the
adapter is up is the test; the log line is `mDNS now answers on ecm`). The
responder's multicast still has to leave the cable, which on Wi-Fi it did
("ping did work"); the cable is a plain switched path, so there is no C6
multicast filter in the way there.

### 9032 -- the card's fonts are Fusion Pixel

Ark Pixel's 12px set stops at about 20,000 ideographs and has no Hangul
syllables; Galmuri11 filled the Hangul, and the rest drew as notdef --
Defeatist's Japanese text had six such kanji (処 変 挿 換 碌 違).
Fusion Pixel Font (TakWolf, who draws Ark) is Ark Pixel first, then
Cubic 11 and Galmuri, on the same 12px grid, all OFL-1.1.

`tools/gen_fusion.py` takes release 2026.08.11's 12px monospaced
"latin" variant whole -- every codepoint but the Private Use Area,
whose Ark icons would shadow U+E000 -- and writes
`fonts/psf/fusion12-half.psfu` (1,078 glyphs) and `fusion12-full.psfu`
(35,175). They replace `ark12-half`, `ark12-full` and `galmuri11-full`;
`gen_psfu.py` lists them first, so the card has five files, not six,
and `gfx_font_licences` names Fusion's, Ark's and Cubic 11's licences
beside the old ones. The source is the release's WOFF2 (via a pinned
npm package; GitHub's release assets are the same font, and `--src`
takes them): outlines of squares on a 100-unit grid, sampled at pixel
centres with the nonzero rule. It is exact: every one of the 32,245
codepoints the old files had is in the new ones, and 32,163 are the
same rows; the 82 that differ are the Hangul Compatibility Jamo, which
Fusion draws from Ark and the old file from Galmuri.

**Metrics are put off.** Every glyph keeps its monospaced cell, 6 or 12
columns plus gfx.c's one, as ark12's did; no proportional advances, no
baseline changes. The regional variants (zh_hans, zh_hant, ja, ko) are
`--variant`; one is on the card at a time. `ark12_min` and the full
built-in `fonts/ark12` (without the option) are unchanged: still Ark.

*Checked:* `make -C test all` on the host -- fonttest (19 checks: every
ark12 glyph from the files, jamo excepted; a damaged Fusion halfwidth
and a missing arabixel each reported, the rest drawing), texttest
424,048, bidiline, logcut, brightness, blit. *Not checked:* the board,
or an app downloading the new files.

### 9033 -- all three Tab5 panels: ST7121, ST7123 and ILI9881C

`lcd_init()` asks the touch controller which panel is fitted, as esp-bsp's
`m5stack_tab5` (`bsp_get_board_version()`) and M5GFX do: firmware
version 1 at 0x55 is an ST7121, 3 an ST7123, and a GT911 at 0x14 the
first boards' ILI9881C. It polls for up to a second, since the touch
engine is slow out of reset; an ST part with another version is taken
for an ST7123 (espp's rule), and no answer at all, or no I2C bus, for
the ST7121, as before. The bus is found by port (0, tab5io's) with
`i2c_master_get_bus_handle()`, so `lcd_init()`'s signature and the box
call are unchanged. `lcd_controller()` and `lcd_controller_name()` say
which it found.

The ST7121 keeps its settings exactly (770 Mbps, 80 MHz, hfp 155, the
driver's own init). The ILI9881C and ST7123 take esp-bsp 1.3.4's lane
rate (1000 Mbps), porches and init tables -- `src/ili9881c_init.h` and
`src/st7123_init.h`, its `priv_include/disp_init_data.h` and
`disp_init_data_1.h` unchanged, Apache-2.0 -- through Espressif's
`esp_lcd_ili9881c` and `esp_lcd_st7123`. The ST7123's 70 MHz is asked
for as the 80 MHz the divider makes of it, hfp 155 keeping its 57.8 Hz,
as the ST7121's was (IDF would do the same, with a warning).

Touch needed nothing: `touch_init()` already finds the GT911 or the
ST712x controller, and drives the ST7121's with the ST7123 driver, as
esp-bsp does.

`esp_lcd_st7123` is required as `"*"`, as esp-bsp requires it; pin it
once the registry is reachable.

*Checked:* lcd.c compiled `-fsyntax-only` against stub headers;
graphics_handler host tests. *Not built* with ESP-IDF (none here, and
the registry is not reachable). *Not run* on any board: the ST7121 path
is the same code with the same numbers; the ST7123 and ILI9881C paths
have never been on a panel.

### 9034 -- the SD host's "src_freq_hz" quieted where it is printed

With no card in, the storage poll tries a mount once a second, and IDF
6.1's SD host driver printed `I (...) SD_HOST: src_freq_hz: 160000000` at
each host init -- in Spurious's log, 52 lines while a card was out for 53
seconds. `sd_mount_at()` set `SD_HOST` to WARN, and the poll's QUIET list
set it to NONE around the mount, but the line is an `ESP_EARLY_LOGI`
(`sd_host_sdmmc.c:119`), and an early log has no tag filtering: IDF's
`esp_log_level.h` checks it against the file's compile-time
`LOG_LOCAL_LEVEL` and the default level only. So
`feckless_storage_handler`'s CMakeLists.txt now compiles
`esp_driver_sdmmc` with `LOG_LOCAL_LEVEL=ESP_LOG_WARN`. That line is the
driver's only INFO (the rest are DEBUG); its warnings and errors still
print. IDF's components are added before a managed one, so the target
exists when this runs; if it ever does not, the build warns and goes
on. The `esp_log_level_set()` that never worked is gone from
`sd_mount_at()`; the QUIET list keeps `SD_HOST` for the driver's
ordinary logs.

*Checked:* in esp-idf at 2ef4b3a, the line is the driver's only
`ESP_EARLY_LOG*` and its only INFO, nothing in it sets `LOG_LOCAL_LEVEL`,
and nothing compares `LOG_LOCAL_LEVEL` in an `#if`. *Not checked:* a
build -- there is no ESP-IDF in the session; a Tab5's next boot with the
slot empty is the test.

### 9035 -- feckless_netform: a Wi-Fi network typed on the screen

Spurious is to download dictionaries on the Tab5, and the user asked for
the network to be added "on screen like errant, no phone". Defeatist
already does that (its u-defeatist-0048): a scan list, the password on
`feckless_keyboard`, the join on a task of its own, saved to wifistore.
It is lifted here whole, so Spurious and the rest use one form rather
than a third copy.

- `netform.c` is Defeatist's, unchanged but for names. Its words were
  `_()` into Defeatist's catalogue; here they are `T()` into the
  component's own table (`netform_text.c`): 30 strings, English and the
  six languages the apps draw, taken from Defeatist's translations.
  `netform_set_language()` picks one ("pt-BR" is "pt"; "zh-CN" only
  whole); anything else draws English. Two strings said "the player"
  and now do not: "Wi-Fi is off." and "That could not be started. Try
  again.", translated anew.
- `netcheck.c` is the part of Defeatist's `portalweb.c` the join needs
  -- the pair's check, the scan's WPA2/WPA3 reading, the order to try,
  hex -- renamed so Defeatist, which keeps its portal, links both.
- `wifijoin.c` and `wifiadd.c` are Defeatist's: try the derived PSK then
  the passphrase on WPA2, the passphrase alone where WPA3 is offered,
  save exactly what joined; scans and joins on a 6 KB task, results
  taken by generation. `wifiadd` now makes its mutex before starting a
  task, so the two can never both make it.
- `netform_run.c` is Defeatist's panel glue (`nf_open`, `nf_poll`,
  `nf_tap`) as `netform_open`, `netform_poll` and `netform_touch`.

Every call it makes in a box is already exported: the Wi-Fi and
wifistore ones in the network section, the task and mutex in the core
list.

*Checked:* `make -C components/feckless_netform/test` -- Defeatist's 66
form checks over the real gfx.c, keyboard and netcheck; a table check
(854) that every `T()` key in netform.c has a row, every row all seven
languages with the same printf conversions, the language choice, and
netcheck's verdicts; every source compiled at -O2 with -Werror against
the network handler's fakes. All under ASan and UBSan. *Not checked:*
an ESP-IDF build (none in the session); `wifiadd`'s and `wifijoin`'s
behaviour, which is Defeatist's as run on its board, but not run here;
the form on a Tab5 in any app -- Spurious's next patch is the first.


### 9036 -- storage_space(): room for a download, and netform's version

Spurious is to download Kiwix files of up to several gigabytes, onto a
card that may be FAT32, where a file stops at 4 GB. Refusing at the
start is better than failing at 90%, and a boxed app could not ask:
`f_getfree()` is in the ABI's storage section but takes a `FATFS **`,
which a box cannot be handed, and the box never answered it.
`storage_space(id, &out)` gives the free bytes, whether the volume is
exFAT, and the largest file it can hold (4 GB less a byte on FAT,
`UINT64_MAX` on exFAT). It is in the storage section and the box's
calls (`box_storage.c`, `boxcalls_names.txt` regenerated). On a FAT32
card with an untrusted FSINFO the first call reads the whole FAT.

An app that imports it will not load under a launcher built before
this; Spurious's next release is the first, with Avoidant updated
beside it.

Also: 9035 gave `feckless_netform` version 0.1.0, and CI's "One
version" check wants every component at the same one; it is 0.13.7
like the rest.

*Checked:* `make -C components/feckless_box_calls/test` (455 calls, the
names file matching the table), the ABI's filter and own-calls tests,
the storage handler's host test. *Not checked:* `storage.c` compiled
with ESP-IDF (none in the session); the numbers on a real card.

### 9037 -- storage_space()'s drive name without snprintf

9036's `snprintf(root, 8, "%d:", drv)` failed Spurious's build:
`-Werror=format-truncation` cannot see that `drv` is a FatFs drive
number, 0 or 1, and counts ten digits. The name is now built by hand,
with `drv` checked against `FF_VOLUMES` (and 9, one digit) first.

*Checked:* the reported line is the only snprintf in `storage_space()`.
*Not checked:* the build -- the user's is the test.

### 9038 -- feckless_keyboard: layouts for the apps' languages

The keyboard typed ASCII and nothing else, and del took a byte -- half of
a UTF-8 character. The apps draw seven languages; a dictionary reader
asked in French could not type *été*. The user's choices: the languages
the apps have (en es fr it pt ja zh-CN), the layout following the screen
language.

- A key types a Unicode code point: `kbd_hit()` can return one above
  0x7F; `kbd_edit()` writes UTF-8 and del takes a whole character. ASCII
  is unchanged, so every caller works as before, and the forms that take
  ASCII only (netform's password, mailform) filter as they did.
- `kbd_t.layout` (`KBD_LAYOUT_*`, zero English) and `kbd_layout_for()`
  from a language code. Spanish, French, Italian and Portuguese have a
  third page between the letters and #+ -- the page key reads "àé", then
  "#+", then "ab" -- with the language's accented letters and marks (ñ ¿
  ¡ for Spanish; œ æ ÿ « » for French; ã õ ª º for Portuguese); shift
  gives the capitals, a slot the language has no accent for keeps its
  plain letter. No euro sign: Ark12 has no glyph for it.
- Japanese: romaji to kana, as an IME without its kanji step, in
  `kbd_type()` -- `kbd_edit()` and then the layout's work. "ka" is か,
  "kyo" きょ, a doubled consonant or "tch" っ, n before a consonant ん, "nn"
  or "n'" ん (a last n waits, as in Microsoft's IME: "konnichiha" needs
  "konnnichiha"), "-" ー; a syllable begun with a capital is katakana, so
  shift lock types a katakana word. The page key goes "#+", "ABC" (the
  letters as typed), "かな". Kanji would need a reading table and a
  candidate bar; not here.
- Chinese types pinyin on the English keyboard; hanzi need the same table
  and bar as kanji.

*Checked:* `make -C components/feckless_keyboard/test`: every pixel of the
band in seven states for each of the seven layouts taps the key drawn
under it (12.4 million taps); the page cycles, accents and their
capitals, a kept letter, UTF-8 edits and del, and 24 romaji cases typed a
key at a time, with the buffer never overrun; the source at -O2 -Werror.
netform's and mail's tests still pass. `make preview` draws each layout's
own page (looked at: every accent has a glyph once the euro was taken
out). *Not checked:* the firmware's build; a Tab5.

### 9039 -- feckless_keyboard: kanji and hanzi candidates

9038 typed kana and pinyin, and stopped there. The user asked for the
kanji step, with Mozc's open dictionary for Japanese and CC-CEDICT for
Chinese, the tables downloaded with the fonts.

- **The strip.** `kbd_t.cands` points at a `kbd_cands_t` the app owns: a
  strip above the keys (`h` high) listing what the text's tail can be
  written as, best first. The tail is the kana at the end of the text on
  ja's kana page, or the a-z letters on zh's keyboard; when the whole of
  it is not a reading, the longest start of it that is ("にほんごを"
  offers 日本語 and leaves を). Japanese adds the reading in katakana last
  (or alone, for a loanword no table has). A tap puts the word in place
  of its reading and looks the rest up; "<" and ">" page. `kbd_type()`
  looks up after every key; `kbd_draw()` draws the strip; the app asks
  `kbd_cands_tap()` before `kbd_hit()`. Drawing and tapping share one
  placement, as the keys share `key_x()`. With `cands` NULL nothing
  changes.
- **No dictionary in the keyboard.** The app answers `lookup()`;
  `kbd_ime_lookup()` is the usual answer, a binary search over a sorted
  table on the card: stdio only (all of it answered in a box), a few
  hundred bytes a step and one 4 KB scan.
- **The tables** (`ime/`, made by `tools/gen_ime.py`): `ime-ja.txt`, 5.2
  MB, 153,134 readings from Mozc's dictionary_oss -- costs under 7000,
  proper nouns under 5000, no word that is its own reading in kana or
  that has Latin letters or digits in it; `ime-zh.txt`, 1.9 MB, 84,711
  pinyin keys from CC-CEDICT's simplified words, in jieba's frequency
  order. Licences checked against the sources and copied beside them:
  Mozc BSD-3-Clause with IPAdic's, ICOT's and the Okinawa dictionary's
  terms; CC-CEDICT CC BY-SA 4.0 (the full text, from SPDX); jieba MIT.
- **With the fonts.** `include/kbd_imefiles.h` names them with sizes and
  sha256, as `gfx_fontfiles.h` does the fonts, and `bump-version.yml`
  attaches them to the release beside the fonts (their sums as
  `SHA256SUMS-ime`); `KBD_IME_TAG` is the component's version, as
  `GFX_FONT_TAG` is the graphics handler's. The first release with them
  is the next tag: v0.13.7's assets are the fonts alone.
  `idf_component.yml` leaves `ime/` and `tools/` out of the component an
  app downloads.

*Checked:* `make -C components/feckless_keyboard/test`: kbdtest as
before; candtest -- every 97th line of both tables, and the first and
last, found as themselves by `kbd_ime_lookup()`, keys that are not there
not found, keys that start each other, a cut at a whole candidate;
typed romaji and pinyin giving the strip's candidates, the longest
start, katakana last; each drawn candidate tapped in, paging there and
back, a text too full left as it was, no strip on ABC, French, or a
romaji still waiting. Both sources at -O2 -Werror. `make preview` draws
the strip over the real table (looked at). *Not checked:* the firmware's
build; a release with the tables attached; a Tab5.

### 9040 -- the forms' tests link kbd_cands.c; the keyboard test's leftovers

CI's host tests failed at netform after 9039: netform's and mail's tests
build the real `feckless_keyboard.c`, which calls `kbd_cands_update()` and
`kbd_cands_draw()` since 9039, and did not build `kbd_cands.c` beside it
("undefined reference to `kbd_cands_draw'"). Both Makefiles name it now.
The 9039 run had checked the keyboard's own tests and not theirs.

Also: the first 9038 sent committed the keyboard test's `render` binary
and its `kb_*.ppm` previews; they are removed, and `test/.gitignore`
names them and the test binaries.

Defeatist's `texttest/Makefile` builds `feckless_keyboard.c` too, from the
managed component; it needs `kbd_cands.c` beside it when it follows
v0.13.8.

*Checked:* every `make -C` and `cmake -P` in `test.yml` run here: all pass
but the console's, which needs `sz` (lrzsz) that CI installs and this
session lacks. *Not checked:* CI itself.

### 9041 -- the Wi-Fi radio sleeps by what it carries

Nothing here had ever set the radio's power save, so it was the driver's
own mode for everything: `WIFI_PS_MIN_MODEM`, by ESP-IDF 6.1's header.
`wifi.c`'s worker now looks at the traffic once a second while joined and
picks one of three. The network stays joined in all of them.

| | Mode | When |
|---|---|---|
| busy | `WIFI_PS_NONE` | 50 KB/s and up, and 5 s after; or our own AP is up |
| normal | `WIFI_PS_MIN_MODEM` | anything less: a radio station, a remote's press |
| quiet | `WIFI_PS_MAX_MODEM` | a minute with under 3 frames in any second |

- **The rule is `include/wifipower.h`**, pure and host-tested. What is
  counted is frames to or from this station and not broadcasts, which
  never stop; they are counted by two functions put in front of the
  station netif's `input` and `linkoutput`, on lwIP's task, at each join.
- **Never quiet while a page is served.** ESP-IDF's Wi-Fi guide says the
  maximum mode may lose broadcasts, and those are how a phone finds
  `<name>.local` and this address (mDNS, ARP).
  `feckless_https_serving()` is new for it: launcher only, not in the ABI.
  So with a remote's page on, this is busy and normal only.
- **`listen_interval` is left at 0**, three beacons; the join and its
  measured retry are as they were.
- **A refusal is taken once**: a C6 whose firmware will not have a mode is
  left alone until the next join, with one line in the log.
- **The log**: `radio sleep: the driver has mode N` at each join (0 none,
  1 minimum, 2 maximum), then a line for each change.
- **`CONFIG_FECKLESS_WIFI_POWER_AUTO`**, on by default, is the component's
  first Kconfig. Off is what was there before 9041, for measuring one
  against the other.

No exported name changes, so an app gets it from its launcher, or from the
shim of its standalone image.

*Checked:* `make -C components/feckless_network_handler/test`, with
wifipowertest new; `wifi.c`'s own counting and applying run on a PC
against a fake driver (each mode reached and left, a second join, a netif
made again, a refusal); both sources compiled for esp32p4 with IDF 6.1's
flags, the option on and off, with stand-ins for `esp_hosted`'s and
`mdns`'s headers. *Not checked:* a linked firmware; a Tab5: whether the
C6's firmware takes the modes, and what any of it is worth in battery.
