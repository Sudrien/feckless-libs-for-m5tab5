# CLAUDE.md

How to work on this repository. Read it before writing a patch.

Ten ESP-IDF components for the M5Stack Tab5, in `components/`, released
together under one tag. `README.md` says what each is.

## Patches

Claude creates `git am`-able patches authored as
`Claude <noreply@anthropic.com>`, and presents each one as soon as it
exists -- a session can end with patches stuck behind it.

Claude must not commit to, push to, branch on, or open a pull request
against the repository. The URL a session is given is for pulling only.
Local commits made to run `git format-patch` stay local.

**Patches are cumulative.** Each applies on top of what is already here,
including patches handed over and not yet pushed. Never hand back a
rewritten copy of a file, and never reissue a corrected version of a
patch that has been handed over: send a follow-up, with the next number,
that changes what needs changing. A patch already handed over is
history.

**A patch has one number, and it is written down once.** The number
runs on from patch to patch across sessions. It is supplied by
`--start-number`, never put in the subject:

    git format-patch --start-number 9 -1 -o out/

gives `0009-<subject>.patch`. Write the subject as the subject.

**Before choosing a number, look at the last one used:** the newest
entry in the series at the end of `ARCHITECTURE.md`, which every patch
adds itself to. Take the next one.

**Where the numbering is now: the 9000 series, on the `v0.13.x`
branch.** 9001-9023 led through v0.10.0 to v0.13.0; the 9000s go on in
v0.13.x's point releases (below), and a new series starts with the next
minor release, which is the next breaking one. The
8000s ran on through v0.8.x and into v0.9.0 (8016, `feckless_mail`, is
in it), so the 9000s start after the v0.9.0 tag and carry the work
toward the next release. A series is named for the release it leads to -- the 0000s toward v0.1.0,
the 2000s toward v0.2.0, the 3000s toward v0.3.0, the 4000s toward
v0.4.0 (and 4003-4006, which came after its tag, in v0.4.1), the 5000s
toward v0.5.0, the 6000s toward v0.6.0 (and 6005-6006, in v0.6.1 and
v0.6.2), the 7000s toward v0.7.0 (7001-7010: nvs migration, the ABI's
last name gaps, `feckless_image_handler`, the image ABI section), the
8000s toward v0.8.0 and on into v0.9.0, the 9000s after v0.9.0 -- so a
patch number
says which release it went into. A point release does not start a
series. Since v0.2.0 every feckless library is here; 1.0.0 waits on the
ABI settling, with file I/O in it. **The first patch after a tag updates this
paragraph** and opens the next series' heading in `ARCHITECTURE.md`.

**The `umode` branch had a numbering of its own: `u-feckless-NNNN`.**
It merged into main before v0.11.0 and takes no more patches; nothing pins
it. Its patches were named `u-feckless-0001-<subject>.patch`, `u-feckless-0002-...`,
and applied to the `umode` branch, not to main. They are numbered from
`--start-number 1` and renamed with the prefix; the subject has neither.
Their `ARCHITECTURE.md` entries are under "The `umode` branch" at the end
of the file, headed `u-feckless-NNNN`, so they cannot clash with a 9000
patch that lands on main meanwhile. Look at the last `u-feckless` entry
for the next number. When the branch merges, its entries move into the
series of the release it goes into.

## Branches and tags (9024)

**Patches go to the release branch, `v0.13.x`, not to main.** A tag is
made on that branch, and so is the bump that follows it. The branch stays
until something breaking.

- **What a point release takes:** new names, new components, new box
  calls, fixes -- anything an app built against the previous tag still
  builds and runs with. These are tagged `v0.13.1`, `v0.13.2`, and so on,
  on `v0.13.x`.
- **What breaking means here:** a name removed from `exports.txt` or a
  section, a signature or a struct an exported function takes changed (a
  new ABI version, below), a component removed or renamed, or a Kconfig an
  app must now set. That is the next minor release: `v0.13.x` merges into
  main, and `v0.14.x` starts from it, before its first tag `v0.14.0`. The
  numbering starts a new series then (the paragraph above).
- **Main** holds the last minor release's starting point and does not
  carry the point releases' bumps, so its `version:` lines lag the branch.
  Nothing should pin main.

**Tagging a point release** (the bump workflow puts a tag `vX.Y.Z` on
`vX.Y.x` when that branch exists, and on main otherwise, 0001 of v0.11.x):

```sh
git fetch origin
git tag v0.13.1 origin/v0.13.x && git push origin v0.13.1
```

**Starting the next minor release**, when something breaking lands --
the branch before the tag, or the bump goes to main:

```sh
git fetch origin
git checkout main && git merge --ff-only origin/v0.13.x   # or a merge, if main moved
git push origin main
git push origin main:refs/heads/v0.14.x
git tag v0.14.0 origin/v0.14.x && git push origin v0.14.0
```

The apps pin a tag, never a branch (`main/idf_component.yml`'s
`version:`), all their feckless components at the same one. A point
release needs no app change unless the app wants what it adds.

**What a patch's `ARCHITECTURE.md` entry says:** its number and
subject, one or two lines of what it does, how it was built or tested,
and -- once a board has run it -- what the log showed.

## The components

- **One tag for all of them.** The `version:` in every
  `components/*/idf_component.yml` is the same, and the tag workflow
  sets them together. `feckless_abi` checks its siblings' versions
  against its own at configure time. **A new component starts at the
  `version:` its siblings have when it is written**, and is checked
  again before handing over: 4003-4005's three were written at 0.3.0,
  landed after v0.4.0's bump, and failed the "One version" check until
  v0.4.1 set them.
- **Siblings by name only.** A component names another in its
  `CMakeLists.txt` (`REQUIRES feckless_drivers`), never as a git
  dependency in its manifest: a component cannot name the tag it is
  about to be. The app's manifest lists every component it uses.
- **Registry dependencies are pinned** in the manifest of the component
  that uses them -- except an Espressif component this repository
  carries a fixed copy of (usb_host_msc, usb_host_uac): that one is
  required by name, named by the app, and the requiring component warns
  at configure time when it is not ours.
- **The Espressif registry is not reachable from a session.** A session
  can build by fetching the registry components' sources from GitHub
  (esp-bsp, esp-iot-solution, esp-usb) into a scratch directory and
  building with `IDF_COMPONENT_MANAGER=0`; a patch says whether it was
  built that way, or not at all.
- **Host tests:** `make -C components/<name>/test` for
  feckless_drivers, feckless_graphics_handler,
  feckless_network_handler, feckless_nvs_handler,
  feckless_image_handler, feckless_keyboard and feckless_libversions.
- **`fatfs` is IDF's, patched at configure time** (3002). Its edits are
  `components/fatfs/tools/patch_fatfs.py`, checked in CI against the
  IDFs the Tab5 projects build with; a new IDF whose FatFs it refuses
  is a patch to that script, never a vendored copy of FatFs.

## The ABI

`components/feckless_abi/exports.txt` is what an app's ELF may take from
its launcher, and its README says what is compatible. Adding a name is a
minor release. Removing one, or changing a signature or a struct an
exported function takes, in any component the ABI exports, is a new ABI
version: `FECKLESS_ABI_VERSION` and `FECKLESS_ABI_SYMBOL` together, in a
major release. The repository's tag and the ABI version are separate
numbers.

**Sections** (3007) are export lists a launcher gives only if it links
their component: `components/feckless_abi/sections/<name>.txt`, each with
its `@symbol`, and `components/feckless_abi_<name>`. A section's version
is its own, by the same rules. The storage section (3008) also pins the
FatFs configuration both sides build with; a change to that list is a
new storage version.
