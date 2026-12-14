#!/usr/bin/env python3
"""Build the native tools of the port for 32-bit Windows: GS replay, platform, file system, input, water
and level script scheduler.

Compiler: `zig c++`, target x86-windows-gnu, C++20. Output goes under local-data/build/.
"""
from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PORT = ROOT / "port"
GRAPHICS = PORT / "graphics"
DEFAULT_OUT = ROOT / "local-data" / "build" / "port"
TARGET = "x86-windows-gnu"
LIBRARIES = ("d3d11", "d3dcompiler_47", "dxguid")
# name -> (source folder, extra libraries); the executable is <name>.exe. One folder = one tool.
TOOLS = {
    "gs_replay": ("graphics", LIBRARIES),
    "ee_tool": ("platform", ()),
    "fs_tool": ("filesystem", ()),
    "pad_tool": ("input", ("user32",)),
    "vu1_tool": ("graphics", ()),
    "water_tool": ("game", ()),
    "script_tool": ("game", ()),
    "objects_tool": ("game", ()),
}
# Files of a folder that belong to a tool of their own (own main): other tools of the folder skip
# them, and the tool builds only these. Folders without an entry here compile every *.cpp.
OWN_SOURCES = {"vu1_tool": ("vu1_interp.cpp", "vu1_tool.cpp"), "water_tool": ("water.cpp", "water_tool.cpp"),
               "script_tool": ("cxx_runtime.cpp", "script_tool.cpp"),
               "objects_tool": ("libc.cpp", "objects_tool.cpp")}
# Functions of decomp/src linked into a tool, unchanged (EE assembly is neutralized by host_check.h).
DECOMP_SOURCES = {
    "water_tool": ("FUN_001bb850", "FUN_001b8988", "FUN_00162de0"),
    "script_tool": (
        "FUN_00171f18", "FUN_00171ea0", "FUN_00171e18", "FUN_00171e50", "FUN_00171e78", "FUN_00171f48",  # scheduler
        "FUN_003812a8", "FUN_00386bd8", "FUN_00386528", "FUN_00386c58", "FUN_00386cf8", "FUN_00386d38",
        "FUN_0019d000", "FUN_0019d090", "FUN_0019d0c0", "FUN_0019d108", "FUN_0019d150", "FUN_0038ab80",  # slots
        "FUN_00380dd0", "FUN_00380ef8", "FUN_00380f18",
        "FUN_00148240", "FUN_001484b0", "FUN_00380ec0",  # task list, debug print
        "FUN_0017c7e8", "FUN_0017c548", "FUN_0017b880", "FUN_0017bf38", "FUN_0017c068", "FUN_0017c138",  # free
        "FUN_0017c160", "FUN_0017c1a0", "FUN_0017c1f8", "FUN_0017cc70", "FUN_0017cd00"),
    "objects_tool": (
        "FUN_00160310", "FUN_0010a8b0",  # visibility and player positions
        "FUN_00183a58", "FUN_00182188", "FUN_00162de0", "FUN_00174ce0", "FUN_00174dc8", "FUN_00174d78",  # update
        "FUN_00188fc8", "FUN_00196cc0", "FUN_00196a78", "FUN_00189ff8", "FUN_001cce68", "FUN_0017b3d8",
        "func_001831D8", "FUN_001b84e8", "FUN_001b8628", "FUN_001819c8", "FUN_001819d0", "FUN_00181b10",  # draw
        "func_00181AC0", "FUN_001817f8", "FUN_00181778", "FUN_00380ec0",
        "FUN_0017c7e8", "FUN_0017c548", "FUN_0017b880", "FUN_0017bf38", "FUN_0017c068", "FUN_0017c138",  # free
        "FUN_0017c160", "FUN_0017c1a0", "FUN_0017c1f8", "FUN_0017cc70", "FUN_0017cd00"),
}


class BuildError(Exception):
    pass


def compiler() -> str | None:
    return shutil.which("zig")


def build_tool(name: str, out_dir: Path = DEFAULT_OUT) -> Path:
    folder, libraries = TOOLS[name]
    zig = compiler()
    if zig is None:
        raise BuildError("zig não está no PATH")
    out_dir = Path(out_dir).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    exe = out_dir / f"{name}.exe"
    own = {f for names in OWN_SOURCES.values() for f in names}
    if name in OWN_SOURCES:
        sources = [PORT / folder / f for f in OWN_SOURCES[name]]
    else:
        sources = [p for p in sorted((PORT / folder).glob("*.cpp")) if p.name not in own]
    env = dict(os.environ)
    env["ZIG_LOCAL_CACHE_DIR"] = str(out_dir / "zig-cache")
    for function in DECOMP_SOURCES.get(name, ()):
        obj = out_dir / f"{function}.o"
        run_zig([zig, "cc", "-target", TARGET, "-std=gnu99", "-O2", "-fno-strict-aliasing", "-fwrapv",
                 "-include", str(ROOT / "decomp" / "include" / "host_check.h"),
                 "-c", str(ROOT / "decomp" / "src" / f"{function}.c"), "-o", str(obj)], out_dir, env)
        sources.append(obj)
    command = [zig, "c++", "-target", TARGET, "-std=c++20", "-O2", "-Wall", "-Wextra",
               *[str(p) for p in sources], "-o", str(exe),
               *["-l" + lib for lib in libraries]]
    run_zig(command, out_dir, env)
    return exe


def run_zig(command: list[str], out_dir: Path, env: dict[str, str]) -> None:
    result = subprocess.run(command, cwd=out_dir, env=env, capture_output=True, text=True,
                            encoding="utf-8", errors="replace")
    if result.returncode:
        raise BuildError(f"zig {command[1]} falhou ({result.returncode}):\n{result.stdout}{result.stderr}")
    if result.stderr.strip():
        print(result.stderr, file=sys.stderr)


def build(out_dir: Path = DEFAULT_OUT) -> Path:
    """The GS replay (kept for gs_replay.py and its tests)."""
    return build_tool("gs_replay", out_dir)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--out-dir", type=Path, default=DEFAULT_OUT)
    parser.add_argument("tools", nargs="*", metavar="tool",
                        help="tools to build (default: all): " + ", ".join(TOOLS))
    args = parser.parse_args(argv)
    names = args.tools or list(TOOLS)
    unknown = [n for n in names if n not in TOOLS]
    if unknown:
        print(f"erro: ferramenta desconhecida: {', '.join(unknown)}", file=sys.stderr)
        return 2
    try:
        for name in names:
            print(build_tool(name, args.out_dir))
    except BuildError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
