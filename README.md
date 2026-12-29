# Portable Justice

An unofficial PC port of Justice League Heroes: a native Windows version of the PlayStation 2 game (USA, `SLUS-21304`), built on a decompilation that rebuilds the original executable `SLUS_213.04` byte for byte. **You bring your own copy of the game.**

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

## Play

1. Download the `.zip` from [Releases](https://github.com/RafaelGMMachado/PortableJustice/releases) and extract it to a folder you can write to.
2. Open `PortableJustice.exe` once. It creates `configuracao.txt` next to it.
3. Write the path of your own disc image (`.iso`, USA version) in the `jogo =` line of that file, and open the game again. RecompLauncher asks for the image instead.

It needs Windows 10 or 11 and a DirectX 11 graphics card. What the port adds:

- **Picture:** resolution up to 8x the original, widescreen (16:9, 16:10, 21:9 and 32:9), full screen, and more than 60 pictures per second on faster screens, with the game running at its own speed. V-Sync, sharpness, motion trail and heat haze can be changed, and there is an optional lighting effect that the original does not have.
- **Controls:** keyboard, Xbox and PlayStation controllers (the PlayStation ones were not tested with a real controller yet), separate buttons for the heroes and for the menus, changed inside the game, and the right button icons on screen. Two people can play on the same PC.
- **Languages:** the five that the disc has (English, Spanish, German, French and Italian) and Brazilian Portuguese. Others can be added with a text file. The voices are always in English.
- **Saves:** normal files, in the folder of the game, with an importer for PCSX2 memory cards (`ImportSaves.exe`).
- **After the story:** in Continued Play, any level and any hero can be chosen.
- **Cheats:** the secret ones of the game, in a page of the pause menu. While one is on there are no achievements, and those that the save keeps turn them off in that save for good.
- **Achievements:** 47, kept on your PC.
- **Texture packs:** put them in the `textures` folder; `CreateTexturePack.exe` makes one from PNG images ([guide](port/textures/README.md)).

Everything is in Options, inside the game, and most of it is also in `configuracao.txt`.

Optional, with your own discs of the other versions, picked in the same menu:

- **PSP:** Supergirl and Black Canary in the shop of the game, three more levels in the middle of the story and four challenge missions.
- **Xbox:** its movies, which have a better picture.

This is an early version: see the notes of the release for what is known to be missing.

## Legal notice

- **You need your own legally obtained copy of the game.** This repository **contains no game data**: no ISO, no executable, no assets and no disassembly. Neither do the releases: without your copy the program does not start the game. The assembly used by the build is generated on your machine, from your copy, by `tools/setup.py`; everything derived from the game stays local and is ignored by Git.
- This is an unofficial fan project, not affiliated with, endorsed or sponsored by the rights holders of the game, its characters or the platform. All trademarks belong to their respective owners.
- No Sony SDK or leaked material is used, and the compiler is not redistributed.
- **License: GPL-3.0** ([`LICENSE`](LICENSE)), for this project's own code and documentation only. It grants nothing for the game, its characters or any other property of its rights holders, nor for the assembly generated from your copy. Never share the files of the game, or a package made with them. The third-party files in `third_party/newlib-1.8.2/` keep their own licenses.

## Status

- The relocatable build reproduces the whole `SLUS_213.04` (SHA-256 `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`), both with and without the C functions.
- In C (2026-12-28): 9,215 of the 10,023 census functions (91.9%), 2,496,724 of 2,730,944 code bytes (91.4%). Game code alone: 8,800 of 8,812 functions (99.9%). What is left is almost all library code, which the port replaces with native versions.
- The PC port (`port/`) runs the whole game from that C code, with native graphics (Direct3D 11), sound, videos, input and saves ([port/README.md](port/README.md)).

## Getting started

The full guide, with requirements, is in **[docs/SETUP.md](docs/SETUP.md)**. In short (Windows):

```powershell
python tools/setup.py --iso "<path to your ISO>"
decomp/tools/build_relocatable.ps1 -OutDir local-data/build/full
```

### Building the PC version

With Python 3.11, [zig](https://ziglang.org/download/) 0.17 on the PATH and the files of your disc:

```powershell
python tools/setup.py --iso "<path to your ISO>"
python tools/asset-extractor/extract_iso_tree.py --iso "<path to your ISO>" --output local-data/extracted-run1 --manifest local-data/manifest-run1.json
python tools/package.py --no-disc
```

The game goes to `local-data/pacote/PortableJustice`. Part of the graphics code is translated from the disc's own programs at this moment, which is why the build needs your copy.

## Layout

```
decomp/        byte-matching decomp (the build keeps producing the reference SHA-256)
  asm/         GENERATED by tools/setup.py (ignored by Git); only ee/entry.ld is tracked
  src/         functions matched in C + functions.tsv / propagation.tsv
  include/     asm/C macros and headers
  config/      splat yaml, symbols, address lists, linker script
  toolchain/   compiler probes, codegen map, permuter validation
  tools/       build, census, diff, permuter, propagation (decomp scripts)
port/          native PC port (app, game, graphics, audio, video, input, saves, platform, filesystem)
tools/         setup.py, check_fresh_clone.py, asset-extractor/, asset-converter/, ROM firewall
third_party/   public third-party code used by the build (see below)
tests/  docs/  CMakeLists.txt (port and asset tools only; the decomp uses decomp/tools/*.ps1)
local-data/    on your machine only: ELF, builds, cache, local settings (ignored by Git)
```

## Core rule

A function or binary is considered matched only when the project’s own reproducible build and byte gate prove it. Guessed names, types, compiler flags, and address interpretations stay hypotheses until supported by evidence.

## Before publishing or sending changes

`python tools/audit_rom_firewall.py` audits the Git index: it rejects game images and screenshots, any `.s` under `decomp/asm/`, long `.word`/`.byte` blocks, disassembly listings and absolute machine paths. `python tools/check_fresh_clone.py --elf <SLUS_213.04>` proves that a fresh clone rebuilds the executable.

## Third-party code and license

This project's own code is under the GNU GPL v3.0 ([`LICENSE`](LICENSE)); see the legal notice above for what it does not cover.

The video decoder (`port/video`) is a rewrite of parts of FFmpeg (LGPL 2.1 or later, used here under the GPL). `third_party/recomp-achievements/` is the achievements library of RecompLauncher, with rcheevos and cJSON; its license allows its use in GPL games.

`third_party/newlib-1.8.2/` holds unedited files from the official newlib 1.8.2 tarball (the game's libc), only those the build needs. They keep their own copyright notices and are distributed under the terms in `third_party/newlib-1.8.2/COPYING.NEWLIB`; origin, SHA-256 and file list are in its `ORIGIN.md`. `third_party/newlib-1.8.2-shim/` has this project's minimal replacements for the GCC headers the compiler package does not ship. No Sony SDK or leaked material is used. A `functions.tsv` row with source `file.c::symbol` builds one function out of such a file; `python decomp/tools/match_newlib.py --newlib <tarball>/newlib --elf <reference> --work <dir>` reports which ones match (`--apply` promotes them).

## Documentation

- [Setup and build](docs/SETUP.md)
- [Project brief and Phase 0 decisions](docs/PROJECT_BRIEF.md)
- [Phase ladder](docs/PHASE_PLAN.md)
- [External references and data boundaries](docs/REFERENCE_DATA.md)
- [Target identity](docs/TARGET_IDENTITY.md)
- [Static executable/module census](docs/MODULE_CENSUS.md)
- [Initial EE entry analysis](docs/EE_ENTRY_ANALYSIS.md)
- [PS2 analysis tools and initial Ghidra results](docs/TOOLING.md)

The BFM-decomp kit is a useful methodological reference, but its installer is pinned to ProjectArchitect 2.0 and its content is calibrated for the PS1/PsyQ generation; this PS2 project uses its own target-specific intake and toolchain evidence.

## Adding a function in C

Each C candidate belongs in `decomp/src/<function>.c` and gets one row in `decomp/src/functions.tsv` with its symbol, start address, exclusive end address, and source filename. Keep global and function references symbolic (`D_xxxxxxxx` / `FUN_xxxxxxxx`); do not hard-code relocated addresses. A function is eligible only after its compiled size matches the assembly range and the instruction diff has been reviewed. Then update its census status to `c` by regenerating `docs/census/functions.json` with `python decomp/tools/census.py` and run the independent census gate documented in `docs/PHASE_PLAN.md`.

The relocatable build reads `decomp/src/functions.tsv` and replaces each listed assembly function at its original ordered input section. It compiles with the pinned SN ee-gcc 2.95.3-136 (`-Os -G8`, defined once as `PINNED_FLAGS` in `decomp/tools/probe_compile.py`; it was `-O2 -G8` until 2026-12-07) and ps2eeas 1.8.19 plus the short-loop rule. Per-function exceptions go in `decomp/config/function_flags.tsv` (TAB columns: function, flags), honoured by the build, `probe_compile.py --function`, `diff_function.py` and `permute.py`; `-AsmOnly` provides the all-assembly control build (`decomp/tools/build_ee_entry.ps1` runs it and compares the whole ELF with the reference). Before adding a row, run `python decomp/tools/diff_function.py FUN_xxxxxxxx decomp/src/FUN_xxxxxxxx.c`; the build rejects size mismatches and non-empty data sections; functions with `jtbl_` jump tables are supported within the limits in `docs/matching/README.md`. Run both build modes and the strict shift gates after updates.

#### C object cache and parallel compilation

The C step does not depend on `-Shift`, so every build compiles the same objects. `decomp/tools/relocatable_c.py` therefore keeps a content-addressed cache of the final `.o` plus the intermediate `.s` files, and compiles cache misses in parallel (the output order of objects, `000000.candidates.s` and the link list is unchanged; with several failures the reported error is the first one in `functions.tsv` order).

- `-CCache <dir>`: cache directory. Default: `$env:JLH_C_CACHE`, else `$env:ORQ_MAIN_REPO\local-data\cache\c-objects` (shared by task worktrees), else `<repo>\local-data\cache\c-objects`.
- `-NoCCache`: ignore the cache (always recompile).
- `-CJobs N`: parallel compilations (default `min(8, CPUs)`; `--jobs` in `relocatable_c.py`, `--cache-dir` for the directory).
- Key = SHA-256 of: function name, start and end, source bytes (plus quoted `#include`d files), compiler id, the flags of that function (pinned `-Os -G8` or its exception), hashes of the driver, `cc1*` binaries and assembler, and of `relocatable_c.py` + `probe_compile.py` + `jump_tables.py` (editing any of these tools invalidates the whole cache). Functions with jump tables also key on the game's table entries.
- Entries are single files written to a unique temp name and moved with `os.replace`, with an internal SHA-256; a truncated or corrupted entry counts as a miss. On a hit the size/own-data checks are repeated; the game's `jtbl_` tables are analysed before the cache is consulted (jump-table limits: `docs/matching/README.md`).
- The step prints hits, misses and elapsed time. Measured with 2,511 C functions (12-core machine, 8 jobs): before, ~11–12 min per build; cold cache ~50 s; warm cache 2–6 s. A whole build with C now takes ~65 s cold and ~20 s warm (was ~7–11 min; about 6.8 min of that was a per-function regex search of the 44 MB assembly for `jtbl_`, now a single index pass).

### Codegen map and permuter

- [Codegen map](docs/CODEGEN_MAP.md): compiler/assembler behaviors proven byte for byte with game functions ("to get X, write Y"), each with a matching source and a non-matching contrast under `decomp/toolchain/codegen/`. Read it before matching a function by hand; for example, `%gp_rel` outside delay slots needs an early `asm(".extern D_x, 4");`.
- Compiler flags: `-Os -G8` is pinned; `probe_compile.py` falls back to `-O2 -G8` for a function without an exception, and `decomp/tools/function_flags.py add|remove|check` maintains the per-function exceptions in `decomp/config/function_flags.tsv`. `decomp/tools/flag_survey.py` regenerates the [flag map](docs/matching/FLAG_SURVEY.md).
- [Permuter](docs/PERMUTER.md): `python decomp/tools/permute.py FUN_xxxxxxxx --start-source near.c --elf <reference ELF> --run --minutes 30` prepares `local-data/build/permuter/<function>/` and runs decomp-permuter on Windows with the pinned toolchain.

### Propagating a matched function

After a root function is listed in `decomp/src/functions.tsv` and its C source has passed `diff_function.py`, refresh the twin catalogue with `python decomp/tools/find_twins.py`. Preview the family with `python decomp/tools/propagate.py FUN_xxxxxxxx --all --dry-run`, or select specific members with `--dest FUN_... FUN_...`. Apply with `--all` or `--dest ...`; the tool derives the symbol renames from splat assembly, writes mechanically renamed C sources, updates `functions.tsv` and `propagation.tsv`, and regenerates the census. It refuses destinations already in C, inconsistent/non-injective renames, jump tables, and functions outside the root's twin family. Verify the result with the independent `check_propagation.py` gate and the normal/AsmOnly SHA builds.
