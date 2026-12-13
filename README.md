# Feckless libraries for M5Tab5

ESP-IDF components for the M5Stack Tab5 (ESP32-P4), in one repository
under one tag:

| Component | What it is |
|---|---|
| `feckless_drivers` | The USB-A host and its USB audio and HID class drivers, a USB keyboard as key events (`kbd.h`), the battery monitor, the RX8130 clock, the touch controller (GT911 or ST7123, probed), audio out |
| `feckless_graphics_handler` | The ST7121 panel and backlight, and gfx: a rotating RGB565 framebuffer with a DMA2D blit, Ark Pixel 12px text with CJK, Greek and IPA, Galmuri 12px Hangul, Arabic shaping and right-to-left lines |
| `feckless_storage_handler` | The microSD slot and USB-A mass storage, mounted and watched, with one arbiter that leases the volume per read |
| `feckless_network_handler` | Wi-Fi through the ESP32-C6 (esp_hosted over SDIO2), a saved-network list in NVS, and USB Ethernet (ASIX, CDC-ECM) on the USB-A port, the wired link preferred when it can route |
| `feckless_nvs_handler` | The NVS partition, a value at a time: brought up once (erased and brought up afresh if unusable), and read and written by namespace and key, with no handle to keep |
| `feckless_image_handler` | Pictures from their bytes: the kind (JPEG, PNG, JPEG XL, GIF) by magic number, a JPEG's baseline-or-not and size, the whole-number fit for small art, and a favicon.ico as a PNG, and the software decoders (stb_image for JPEG and GIF, pngle for PNG, J40 for JPEG XL) to RGB565; the hardware JPEG engine and drawing to follow |
| `feckless_keyboard` | An on-screen keyboard drawn with gfx and driven by the app's own taps: four rows staggered as a real keyboard's, a number row, shift and caps lock, and a symbol page |
| `feckless_console` | Line commands on the USB-C port -- volumes, listing, SHA-256, rm, mkdir -- and files to the card or a drive by YMODEM and YMODEM-G, with a firmware's own commands added: Avoidant's console, for any firmware |
| `feckless_chooser` | A file chooser drawn with gfx and driven by the app's keys and taps: a folder's entries from `storage_list.h`, a row each with size and date, into folders and back out; the app's filter decides what is listed and the app what a chosen file means |
| `feckless_netform` | Adding a Wi-Fi network on the device's own screen: the scan as a list, the password typed on `feckless_keyboard`, joined on a task of its own and saved to wifistore as it joined (PSK or passphrase by WPA2/WPA3), its words in seven languages -- Defeatist's, for any app |
| `feckless_mail` | The outgoing mail account -- SMTP server, TLS or STARTTLS, login, app password, From and To -- in NVS for a launcher and its apps to share, a form to set it, drawn with gfx and typed on `feckless_keyboard` or a USB keyboard, and `mailsend()` to send with it over TLS or STARTTLS (from a boxed app, the launcher sends it, 9021) |
| `feckless_libversions` | The libraries an app was built from, with versions and licences, as a table: `libversions.h` and `libversions.tsv`, generated at configure time from the lock, vendored components, the fonts, the image decoders' pins and the app's own rows; drawing it is the app's |
| `feckless_camera` | The SC202CS camera on MIPI CSI, as luma frames, through esp_video; it takes the I2C bus from `feckless_drivers`' tab5io as an argument |
| `fatfs` | ESP-IDF's own fatfs with exFAT: it stands in for IDF's, and builds the installed IDF's FatFs from a copy patched at configure time |
| `usb_host_msc` | Espressif's USB mass storage class driver 1.3.0, with the Tab5's fixes (Apache-2.0) |
| `usb_host_uac` | Espressif's USB audio class driver 1.5.0, with the Tab5's fixes (Apache-2.0) |
| `feckless_umode` | RISC-V user mode for the ESP32-P4 under FreeRTOS: a context that runs in U-mode until it traps, and the PMP grants that say what it may touch (the `umode` branch) |
| `feckless_box_libc` | The part of libc an app built for a box links into its own ELF, and `feckless_abi_box_elf()` (the `umode` branch) |
| `feckless_box_calls` | What a launcher answers a boxed app with: the call table for `feckless_umode_load()`, every pointer checked (the `umode` branch) |
| `feckless_abi` | The ABI between a launcher and the apps it loads with esp_elf: the list of symbols an app's ELF may take from the launcher, and the build check |
| `feckless_abi_storage` | The ABI's storage section: the storage handler, FatFs and file I/O for apps, from a launcher that links it, and the FatFs configuration both sides share |
| `feckless_abi_nvs` | The ABI's nvs section: `feckless_nvs_handler` for apps, from a launcher that links it and brings NVS up |
| `feckless_abi_camera` | The ABI's camera section: `feckless_camera` for apps, from a launcher that links it and is configured for the camera |
| `feckless_abi_image` | The ABI's image section: the hardware JPEG decoder for apps, from a launcher that links it |
| `feckless_abi_crypto` | The ABI's crypto section: a SHA-256 for apps (PSA, on Mbed TLS 4.0 of IDF 6), from a launcher that links it |
| `feckless_abi_audio` | The ABI's audio section: Espressif's esp_audio_codec decoders for apps, from a launcher that links it |
| `feckless_abi_network` | The ABI's network section: the network handler, sockets, esp_netif and HTTP for apps, from a launcher that links it, and the configuration both sides share |

Each is in `components/`, with its own README.

They were repositories of their own, each tagged on its own:
feckless-drivers-for-m5tab5, feckless-graphics-handler-for-m5tab5,
feckless-storage-handler-for-m5tab5 and feckless-abi-for-m5tab5 until
v0.1.0, feckless-network-handler-for-m5tab5 and feckless-camera-for-m5tab5
until v0.2.0, now archived. `ARCHITECTURE.md` says what each was imported at.

## Using them

Name each component the project uses, all at the same tag:

```yaml
# main/idf_component.yml
dependencies:
  feckless_drivers:
    git: https://github.com/Sudrien/feckless-libs-for-m5tab5.git
    path: components/feckless_drivers
    version: "v0.3.0"
  feckless_graphics_handler:
    git: https://github.com/Sudrien/feckless-libs-for-m5tab5.git
    path: components/feckless_graphics_handler
    version: "v0.3.0"
```

Pin a tag, or follow `main`, the only branch (9029). Point releases
(`v0.13.1`, ...) add and fix, and an app built against an earlier tag of
the same minor release builds with a later one; something breaking is the
next minor tag (`CLAUDE.md`, "One branch: main").

The components require each other by name, not by a git dependency, so
the project's manifest is the one place a tag is written. Which ones a
component needs:

- `feckless_abi`: `feckless_drivers` and `feckless_graphics_handler`.
- `feckless_abi_storage`: `feckless_abi`, `feckless_storage_handler`
  and `fatfs`, and so `usb_host_msc`.
- `feckless_abi_nvs`: `feckless_abi` and `feckless_nvs_handler`.
- `feckless_abi_camera`: `feckless_abi` and `feckless_camera`.
- `feckless_abi_image`: `feckless_abi` (the hardware decoder is IDF's `esp_driver_jpeg`).
- `feckless_abi_crypto`: `feckless_abi` (the functions are IDF's `mbedtls`).
- `feckless_abi_audio`: `feckless_abi`, and `espressif/esp_audio_codec` 2.5.0 from the registry, which its manifest pins.
- `feckless_abi_network`: `feckless_abi` and `feckless_network_handler`.
- `feckless_drivers`: a `usb_host_uac` component, by name -- since
  v0.3.0 `usb_host_uac` from here, which every project using the
  drivers now names (v0.1.0 and v0.2.0 pinned the registry's).
- `feckless_storage_handler`: a `usb_host_msc` component, by name --
  `usb_host_msc` from here, Espressif's 1.3.0 with the Tab5's fixes
  (configure warns about any other). For
  exFAT cards and drives, `fatfs` from here as well -- IDF's own is
  FAT32 only.
- `feckless_network_handler`: `esp_usbh_asix`, from
  github.com/Sudrien/esp_usbh_asix at v0.1.0, which its manifest pins;
  and since 9003 `feckless_storage_handler`, whose `storage_io` lease
  `feckless_fetch` writes the card through.
- `feckless_camera`: nothing by name; `camera_init()` takes the bus,
  and the panel's bring-up (`lcd_init()`) powers the MIPI PHY it shares,
  so it runs after that.
  On P4 silicon before v3 (the Tab5s so far), an `esp_ipa` the app
  supplies: the component's README says why.
- `feckless_nvs_handler`: nothing by name; IDF's `nvs_flash`.
- `feckless_image_handler`: nothing by name; IDF's `heap` for the allocator.
- `feckless_keyboard`: `feckless_graphics_handler`, for gfx. It links into an
  app's ELF (`ELF_COMPONENTS`); its gfx calls are the ABI's.
- `feckless_chooser`: `feckless_graphics_handler` and
  `feckless_storage_handler`. It links into an app's ELF; its gfx calls
  are the core list's, its storage calls the ABI's storage section.
- `feckless_netform`: `feckless_graphics_handler`, `feckless_keyboard` and
  `feckless_network_handler`. It links into an app's ELF; its gfx calls
  are the core list's, its Wi-Fi and wifistore calls the ABI's network
  section, its task and mutex the core list's.
- `feckless_mail`: `feckless_nvs_handler`, `feckless_graphics_handler` and
  `feckless_keyboard`. It links into an app's ELF; its NVS calls are the
  ABI's nvs section, its gfx calls the core list's. `mailsend()` also
  needs IDF's `lwip`, `mbedtls` and `esp_timer`, and is not in the ABI: a
  standalone firmware calls it, an ELF app cannot yet.
- `feckless_libversions`: nothing; nothing to link. In the build that
  compiles the code including it (an ELF's `elf/`), with the component in
  that build (main `REQUIRES` it, or it is in `COMPONENTS`), after
  `project()`: `feckless_libversions(${main_lib} NAME "App" LICENSE MIT
  [NO_IDF] [EXTRA "module|checkout|licence" ...])` writes `libversions.h`
  and `libversions.tsv` and puts the header on main's include path.
- `feckless_graphics_handler`, `feckless_network_handler`,
  `feckless_nvs_handler`, `feckless_image_handler` and `feckless_camera`: nothing of each other's.

`feckless_abi` fails the build if a sibling it requires is at another
version than its own.

## Licence

MIT (`LICENSE`), except the font data in
`components/feckless_graphics_handler/fonts`: Ark Pixel and Galmuri are
OFL-1.1, Arabixel Basic is CC BY 4.0. That component's README says what
goes with a firmware built with them.
