# Setup: from the clone to an identical `SLUS_213.04`

You need your **own legal copy** of Justice League Heroes for PlayStation 2, USA version (`SLUS-21304`). The repository has no game data, and nothing here downloads the game.

## 1. Requirements

The build runs on **Windows** (PowerShell 5.1 or newer).

| What | Version | What for |
|---|---|---|
| Git | any recent one | cloning; the gates audit the index |
| Python | 3.11 (the tested one), on the PATH as `python` | all the scripts (standard library only) |
| splat + dependencies | [`decomp/tools/requirements-splat.txt`](../decomp/tools/requirements-splat.txt) | generating the asm from your copy |
| PS2DEV (Windows package) | `v2.0.0` | assembler, linker, `objcopy`, `nm` |
| MINGW32 DLLs | zstd, iconv, libgcc, winpthreads | the PS2DEV executables are 32-bit |
| SN ProDG `ee-gcc` | `2.95.3-136` (cc1) **and** `2.95.2-273a` (assembler ps2eeas 1.8.19) | compiling the C functions |
| zig | on the PATH | the PC port, and the portability gate (`decomp/tools/check_portability.py`) |
| WSL | optional | only for trying Sony's Linux `ee-gcc` versions; the build does not use it |

Optional, for matching functions: decomp-permuter ([PERMUTER.md](PERMUTER.md)), m2c, Ghidra ([TOOLING.md](TOOLING.md)).

## 2. Root of the tools

All the scripts look for the tools in a single root (`<tools>`), in this order:

1. the environment variable `JLH_TOOLS`;
2. `tools_root` in `local-data/setup.json` (written by `python tools/setup.py --tools <folder>`);
3. the default: `\Tools\JusticeLeagueHeroes` on the drive where the repository is.

Expected layout:

```
<tools>/
  ps2dev/              PS2DEV package (ee/bin/mips64r5900el-ps2-elf-as.exe, ...)
  runtime32/           MINGW32 DLLs used by PS2DEV
  compilers/
    ee-gcc2.95.3-136/      bin/ee-gcc.exe, lib/gcc-lib/ee/2.95.3/cc1.exe
    ee-gcc2.95.2-273a/     bin/ee-gcc.exe, lib/.../ps2eeas.exe
  splat-venv/          venv with splat
```

### PS2DEV and DLLs

Download the Windows package from the [PS2DEV releases](https://github.com/ps2dev/ps2dev/releases) and check its SHA-256 against the one published in the release. The DLLs (`libzstd.dll`, `libiconv-2.dll`, `libcharset-1.dll`, `libgcc_s_dw2-1.dll`, `libwinpthread-1.dll`) come from the `mingw32` packages of [MSYS2](https://packages.msys2.org/).

### SN compiler

The project **does not distribute** the compiler. The decompilation community publishes the Windows packages used by decomp.me in the releases of [`decompme/compilers`](https://github.com/decompme/compilers/releases): download `ee-gcc2.95.3-136` and `ee-gcc2.95.2-273a` and extract each one to `<tools>/compilers/<name>/`. Check for yourself whether you may use them where you live.

### splat

```powershell
python -m venv <tools>\splat-venv
<tools>\splat-venv\Scripts\python.exe -m pip install -r decomp\tools\requirements-splat.txt
```

Another Python works if it is given with `--splat-python <python.exe>` (kept in `local-data/setup.json`) or `JLH_SPLAT_PYTHON`. The versions of splat64, spimdisasm and rabbitizer are checked: another version would generate different asm. The review of the dependencies is in [DEPENDENCY_REVIEW.md](DEPENDENCY_REVIEW.md).

## 3. Preparing the repository

```powershell
python tools/setup.py --iso "<path to your ISO>"
# or, if you already have the extracted executable:
python tools/setup.py --elf "<path to SLUS_213.04>"
```

The command:

1. checks the SHA-256 (ISO `c264aa89d3681d0f7893d546d1a3c8d4d16078a268c8c5bab5b4ce47d4804a4d`; executable `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`) and stops with a clear message if it is another region or revision;
2. writes the executable to `local-data/target/SLUS_213.04`;
3. keeps the chosen paths in `local-data/setup.json`;
4. generates `decomp/asm/cod/`, `decomp/asm/data/cod/` and `decomp/asm/ee/elf_container.s` (about 1 minute).

Running it again does not redo what is up to date. `python tools/setup.py --check` only checks (code 1 if something changed). The build scripts call `setup.py --ensure`, which generates what is missing or what became old after a change in the configuration; an asm file edited by hand for an experiment is kept, with a warning (run `setup.py` to restore it).

## 4. Build and proof

```powershell
decomp/tools/build_relocatable.ps1 -OutDir local-data/build/full             # with the C functions
decomp/tools/build_relocatable.ps1 -OutDir local-data/build/asm -AsmOnly     # asm-only control
decomp/tools/build_ee_entry.ps1                                              # -AsmOnly + byte by byte comparison
Get-FileHash local-data/build/full/SLUS_213.04 -Algorithm SHA256
```

The SHA-256 must be `9f21fe99c96ddad20316b125541baca8b9094a2234b0adf22bc0d8c4b0ba6337`.

Tests and gates:

```powershell
python -X utf8 -m unittest discover -s tests
python tools/audit_rom_firewall.py
python decomp/tools/check_portability.py
python tools/check_fresh_clone.py --elf local-data/target/SLUS_213.04
```

## How the asm is generated

`tools/setup.py` runs splat (`decomp/config/slus_213.04.yaml`) in a work folder in `local-data/`, without touching any versioned file, and applies two adjustments described only by addresses:

- `decomp/config/function_starts.txt`: function starts that splat merges with the dead code before them;
- `decomp/config/text_word_ranges.txt`: ranges of dead code (and the padding next to it) written as `.word`, without a function label.

New dead code in `docs/census/dead_code.tsv` also needs a range in `text_word_ranges.txt`. The VU area (`29FFE0.s`) and the ELF container (`elf_container.s`) are read directly from your executable.

## Common problems

The messages of the scripts are in Portuguese:

- `SHA-256 ... não confere` (the SHA-256 does not match): the copy is not the USA `SLUS-21304`, or the image was modified.
- `splat nas versões fixadas não encontrado` (splat not found in the pinned versions): create the venv of section 2.
- `PS2DEV não encontrado` / `toolchain fixado ... não encontrada` (PS2DEV or the pinned toolchain not found): set `JLH_TOOLS` and check the layout.
- PowerShell execution policy: use `powershell -ExecutionPolicy Bypass -File <script>`.
