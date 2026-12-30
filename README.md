# Portable Justice

An unofficial PC port of Justice League Heroes: a native Windows version of the PlayStation 2 game (USA, `SLUS-21304`), built on a decompilation that rebuilds the original executable `SLUS_213.04` byte for byte. **You bring your own copy of the game.**

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

## Play

1. Download the `.zip` from [Releases](https://github.com/RafaelGMMachado/PortableJustice/releases) and extract it to a folder you can write to.
2. Open `PortableJustice.exe` once. It creates `settings.txt` next to it.
3. Write the path of your own disc image (`.iso`, USA version) in the `game =` line of that file, and open the game again. RecompLauncher asks for the image instead.

It needs Windows 10 or 11 and a DirectX 11 graphics card. What the port adds:

- **Picture:** resolution up to 8x the original, widescreen (16:9, 16:10, 21:9 and 32:9), full screen, and more than 60 pictures per second on faster screens, with the game running at its own speed. V-Sync, sharpness, motion trail and heat haze can be changed, and there is an optional lighting effect that the original does not have.
- **Controls:** keyboard, Xbox and PlayStation controllers (the PlayStation ones were not tested with a real controller yet), separate buttons for the heroes and for the menus, changed inside the game, and the right button icons on screen. Two people can play on the same PC.
- **Languages:** the five that the disc has (English, Spanish, German, French and Italian) and Brazilian Portuguese. Others can be added with a text file. The voices are always in English.
- **Saves:** normal files, in the folder of the game, with an importer for PCSX2 memory cards (`ImportSaves.exe`).
- **After the story:** in Continued Play, any level and any hero can be chosen.
- **Cheats:** the secret ones of the game, in a page of the pause menu. While one is on there are no achievements, and those that the save keeps turn them off in that save for good.
- **Achievements:** 47, kept on your PC.
- **Texture packs:** put them in the `textures` folder; `CreateTexturePack.exe` makes one from PNG images ([guide](port/textures/README.md)).

Everything is in Options, inside the game, and most of it is also in `settings.txt`.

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

- The PC port (`port/`) runs the whole game from the C code of the [decompilation](decomp/README.md), with native graphics (Direct3D 11), sound, videos, input and saves ([port/README.md](port/README.md)).

## Building the PC version

With Python 3.11, [zig](https://ziglang.org/download/) 0.17 on the PATH and the files of your disc:

```powershell
python tools/setup.py --iso "<path to your ISO>"
python tools/asset-extractor/extract_iso_tree.py --iso "<path to your ISO>" --output local-data/extracted-run1 --manifest local-data/manifest-run1.json
python tools/package.py --no-disc
```

The game goes to `local-data/pacote/PortableJustice`. Part of the graphics code is translated from the disc's own programs at this moment, which is why the build needs your copy.

Requirements and details are in [docs/SETUP.md](docs/SETUP.md).

## Decompilation

The port is built on a decompilation that rebuilds the original executable byte for byte, with 91.9% of its functions in C. Its status, how to rebuild the executable and how to add a function are in **[decomp/README.md](decomp/README.md)**.

## Layout

```
port/          native PC port (app, game, graphics, audio, video, input, saves, platform, filesystem)
decomp/        the decompilation, whose C code the port uses (see decomp/README.md)
tools/         setup.py, package.py, check_fresh_clone.py, asset-extractor/, asset-converter/, ROM firewall
third_party/   public third-party code used by the build (see below)
tests/  docs/  CMakeLists.txt (port and asset tools only)
local-data/    on your machine only: files of the disc, builds, cache, local settings (ignored by Git)
```

## Before publishing or sending changes

`python tools/audit_rom_firewall.py` audits the Git index: it rejects game images and screenshots, any `.s` under `decomp/asm/`, long `.word`/`.byte` blocks, disassembly listings and absolute machine paths. `python tools/check_fresh_clone.py --elf <SLUS_213.04>` proves that a fresh clone rebuilds the executable.

## Third-party code and license

This project's own code is under the GNU GPL v3.0 ([`LICENSE`](LICENSE)); see the legal notice above for what it does not cover.

The video decoder (`port/video`) is a rewrite of parts of FFmpeg (LGPL 2.1 or later, used here under the GPL). `third_party/recomp-achievements/` is the achievements library of RecompLauncher, with rcheevos and cJSON; its license allows its use in GPL games.

`third_party/newlib-1.8.2/` holds unedited files from the official newlib 1.8.2 tarball (the game's libc), only those the build needs. They keep their own copyright notices and are distributed under the terms in `third_party/newlib-1.8.2/COPYING.NEWLIB`; origin, SHA-256 and file list are in its `ORIGIN.md`. `third_party/newlib-1.8.2-shim/` has this project's minimal replacements for the GCC headers the compiler package does not ship. No Sony SDK or leaked material is used.
