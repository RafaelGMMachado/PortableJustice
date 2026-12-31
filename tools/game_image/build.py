#!/usr/bin/env python3
"""Liga todo o C de decomp/src num executável só, com os dados nos endereços do console.

    python tools/game_image/build.py [--repo PASTA] [--out PASTA]

Cada D_xxxxxxxx vale o próprio endereço, e a RAM do console faz parte do executável (ram_section.py). No endereço de cada função fica um
salto para a versão nativa: ponteiros de função guardados na memória valem dos dois lados. Serve para conferir o C
(tools/game_image/compare.py); não é o jogo. Só o que mudou é recompilado. `--repo`: outra cópia de trabalho, como a de uma tarefa da fila,
que aproveita os objetos já compilados da principal quando o arquivo é igual.
"""
import argparse
import functools
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent)]
import build_port  # noqa: E402
import ram_section  # noqa: E402
import sdl3  # noqa: E402
import vu_translate  # noqa: E402

ROOT = HERE.parents[1]


def main_folder():
    """A pasta principal do repositório, onde ficam os dados do jogo: as cópias de trabalho (git worktree) usam os dela."""
    if chosen := os.environ.get("JLH_MAIN"):
        return Path(chosen)
    try:
        done = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=ROOT, capture_output=True, text=True, encoding="utf-8")
    except OSError:  # sem git
        return ROOT
    main = Path(done.stdout.strip()).parent
    return main if done.returncode == 0 and (main / "local-data").is_dir() else ROOT


MAIN = main_folder()
CACHE = MAIN / "local-data" / "build" / "game-image" / "cache"  # um objeto por conteúdo de arquivo: serve a todas as cópias
FAST = ["-std=c++20", "-O3", "-msse4.1", "-fno-rounding-math"]  # o que não é conta do jogo
GUARD = "-fstack-protector-all"  # --guard: cada função confere, ao sair, se algo passou do fim dos locais dela
GUARDED = False
FLAGS = ["-target", build_port.TARGET, "-fno-strict-aliasing", "-fwrapv", "-mno-ms-bitfields", "-frounding-math", "-Dfabsf=__builtin_fabsf", "-w"]
INCLUDE = re.compile(rb'^[ \t]*#[ \t]*include[ \t]+"([^"\n]+)"', re.M)
NAME = re.compile(r"_?(?:FUN|func)_([0-9a-fA-F]{8})$")
CONSTRUCTOR = re.compile(r"\(\s*1\s*,\s*0xFFFF\s*\)", re.I)
# Apelidos dados com asm("...") num .c e nomes do sistema do console.
ALIASES = {"_D_X": 0x003F7B20, "_semaVblank": 0x003FAAA4, "_CreateThread": 0x00349000}


# No programa (--app), estes arquivos do jogo leem o controle do personagem (port/app/hero_pads.cpp), e não o dos menus. Os que só comparam os dois
# controles ou perguntam se estão ligados ficam como são.
HERO = {**{int(name, 16): "-DFUN_001cce80=port_hero_pad" for name in (
            "001df3a0 001eaf48 0012a298 00133d80 00137560 0016b5c0 001c2160 001d2628 001d3ea0 001d7c78 001ee8a0 001f1708 00214658 0022abf0 002346c8 00237be8 "
            "00272ed8 00273260 002ec5b0 00320f70").split()},
        **{int(name, 16): "-DFUN_00189e88=port_hero_port" for name in "0010bd10 0010c150 0010c6d0 0010cf60 00110150 00168728".split()},
        0x0015F950: "-DD_005CE798=port_hero_pads"}


# As funções em que port/app/achievement_hooks.cpp entra na frente: a do jogo continua no programa, com o nome game_endereço.
HOOKS = {int(name, 16): f"-DFUN_{name}=game_{name}" for name in (
    "001115d8 001ad2b0 001ad3a8 001ad4c0 0011b418 0011b728 001154c0 00119268 0013ad40 00162668 00163408 00165ec8 001aa820 001abe48 001c0070 001c47e0 001e70d0 001eabf0 001ebf78 00202960 00204118 002209f0 0021ec60 0022a4c0 0022c0e8 0022c5f8 002323b8 0025db88 00262580 002b8770 00338800").split()}


# Os que só se mexem com um herói perto: com a imagem mais larga o alcance cresce (port/app/reach.c). Emblemas (JLH) e objetos de animação simples.
NEAR = {int(name, 16): "-DFUN_00181f50=port_near" for name in "002a3548 002a4158".split()}


def changed(source, app):
    match = app and source.suffix == ".c" and source.parent.name == "src" and NAME.match(source.stem)
    return [table[int(match[1], 16)] for table in (HERO, HOOKS, NEAR) if match and int(match[1], 16) in table]


ASM = re.compile(r'\b(?:asm|__asm__)\s*(?:volatile|__volatile__)?\s*\(\s*"\s*((?!\.extern|D_|F_)[^"\s$][^"]*)"')
COPY = re.compile(r'\b(?:asm|__asm__)\s*(?:volatile)?\s*\(\s*""\s*:\s*"=[rfg]"\s*\(((?:[^()]|\([^()]*\))*)\)\s*:\s*"0"\s*\(((?:[^()]|\([^()]*\))*)\)')


def leftover_asm(source):
    """A primeira instrução do EE que o PC compilaria como nada (host_check.h apaga os asm), ou None."""
    hidden, stack, text = False, [], []
    for line in source.read_text(encoding="utf-8", errors="replace").splitlines():
        word = line.replace(" ", "").strip().replace("#ifdefined(__mips__)", "#ifdef__mips__").replace("#if!defined(__mips__)", "#ifndef__mips__")
        if word.startswith("#if"):
            stack.append(hidden)
            hidden = hidden or word.startswith("#ifdef__mips__")
            stack.append(word)
        elif word.startswith("#else") and stack:
            hidden = stack[-2] or stack[-1].startswith("#ifndef__mips__")
        elif word.startswith("#endif") and stack:
            stack.pop()
            hidden = stack.pop()
        elif not hidden:
            text.append(line)
    text = re.sub(r"/\*.*?\*/", "", "\n".join(text), flags=re.S)
    for found in ASM.finditer(text):
        if set(re.split(r"\\[nt]|\s", found[1])) - {"nop", ""}:
            return found[1]
    for found in COPY.finditer(text):  # vazio, mas passa um valor de uma variável para outra
        if re.sub(r"\s", "", found[1]) != re.sub(r"\s", "", found[2]):
            return f"{found[1]} = {found[2]}"
    return None


def run(command, folder=None):
    env = dict(os.environ, ZIG_LOCAL_CACHE_DIR=str(CACHE.parent / "zig-cache"))
    env.setdefault("ZIG_GLOBAL_CACHE_DIR", str(MAIN / "local-data/build/zig-global"))  # fora do disco do sistema
    done = subprocess.run(command, cwd=folder, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return done.returncode, done.stderr


@functools.lru_cache(None)
def header_text(path):
    """Um cabeçalho com tudo o que ele inclui."""
    data = path.read_bytes().replace(b"\r\n", b"\n")
    return data + b"".join(header_text(path.parent / name.decode()) for name in INCLUDE.findall(data) if (path.parent / name.decode()).exists())


def digest_of(source, repo):
    """O que muda o objeto: o arquivo, os cabeçalhos dele e as opções."""
    digest = hashlib.sha1("2".join(FLAGS).encode() + source.name.encode())
    if source.suffix == ".c":
        digest.update(header_text(repo / "decomp" / "include" / "host_check.h"))
    digest.update(header_text.__wrapped__(source))  # sem guardar: com os cabeçalhos dentro, os arquivos do jogo passam de 1 GB
    return digest.hexdigest()


def renamed(data):
    """O objeto com as funções definidas nele chamadas _N_endereço; (dados, {endereço: nome}, nomes usados).

    As chamadas vão direto à versão nativa. O endereço de uma dessas funções usado como valor continua o do console: é o que o resto do jogo
    guarda e compara (uma tarefa que se tira da lista pelo próprio endereço, por exemplo).
    """
    data, extra, defined, used, outside = bytearray(data), b"", {}, set(), {}
    table, count = struct.unpack_from("<2I", data, 8)
    names = table + 18 * count
    size, i = struct.unpack_from("<I", data, names)[0], 0
    while i < count:
        at = table + 18 * i
        value, section, _, kind, more = struct.unpack_from("<IhHBB", data, at + 8)
        if kind == 2:
            if data[at:at + 4] != b"\0\0\0\0":
                name = data[at:at + 8].rstrip(b"\0").decode()
            else:
                start = names + struct.unpack_from("<I", data, at + 4)[0]
                name = data[start:data.index(b"\0", start)].decode()
            match = NAME.match(name)
            if section == 0 and value == 0:
                used.add(name)
            elif match:
                defined[int(match[1], 16)] = f"_N_{match[1].lower()}"
                struct.pack_into("<2I", data, at, 0, size + len(extra))
                extra += defined[int(match[1], 16)].encode() + b"\0"
                used.add(name)
                outside[i] = name
        i += 1 + more
    added = {}  # os nomes do console, de fora do objeto, para quem quer o endereço
    header = 20 + struct.unpack_from("<H", data, 16)[0]
    for section in range(struct.unpack_from("<H", data, 2)[0]):
        relocations, _, total = struct.unpack_from("<IIH", data, header + 40 * section + 24)
        if total == 0xFFFF:
            raise SystemExit("objeto com relocações demais")
        for at in range(relocations, relocations + 10 * total, 10):
            symbol, kind = struct.unpack_from("<IH", data, at + 4)
            if kind == 6 and symbol in outside:  # IMAGE_REL_I386_DIR32
                struct.pack_into("<I", data, at + 4, added.setdefault(symbol, count + len(added)))
    symbols = b""
    for symbol in added:
        symbols += struct.pack("<2IIhHBB", 0, size + len(extra), 0, 0, 0x20, 2, 0)
        extra += outside[symbol].encode() + b"\0"
    struct.pack_into("<I", data, 12, count + len(added))
    struct.pack_into("<I", data, names, size + len(extra))
    data[names + size:names + size] = extra
    data[names:names] = symbols
    return bytes(data), defined, used


def compile_one(source, repo, flags):
    """(objeto na memória guardada, erro)."""
    digest = digest_of(source, repo)
    if flags == FAST or GUARD in flags or flags[-1].startswith("-D"):
        digest = hashlib.sha1(digest.encode() + "".join(flags).encode()).hexdigest()
    left = source.suffix == ".c" and source.parent.name == "src" and leftover_asm(source)
    if left:
        return source, None, f"error: asm do EE sem versão para o PC: {left[:60]}"
    target = CACHE / digest[:2] / f"{digest}.o"
    if not target.exists():
        target.parent.mkdir(parents=True, exist_ok=True)
        part = target.with_suffix(f".{os.getpid()}.o")
        code, error = run(["zig", "c++" if source.suffix == ".cpp" else "cc", *FLAGS, *flags, "-c", str(source), "-o", str(part)])
        if code:
            return source, None, error
        os.replace(part, target)
    return source, target, None


def build(repo=ROOT, out=None, workers=3, app=False):
    """(o executável, as funções nativas, {arquivo: erro de compilação})."""
    repo, out = Path(repo).resolve(), Path(out or Path(repo) / "local-data" / "build" / ("game-app" if app else "game-image")).resolve()
    out.mkdir(parents=True, exist_ok=True)
    with build_port.only_one(out / "lock"):  # uma ligação por vez em cada pasta
        return link(repo, out, workers, app)


def achievements_library(repo):
    """A biblioteca das conquistas, como veio: (o arquivo, as opções)."""
    home = repo / "third_party" / "recomp-achievements"
    include = [f"-I{home / name}" for name in ("include", "cjson", "rcheevos/include", "rcheevos/src")]
    return {path: ["-O2", *include, "-DCJSON_HIDE_SYMBOLS", "-DRC_DISABLE_LUA"] for folder in ("src", "cjson", "rcheevos/src/runtime", "rcheevos/src/util") for path in sorted((home / folder).glob("*.c"))}


def program(repo, app):
    """(os arquivos do programa: os primeiros valem no lugar do C do jogo, as bibliotecas do Windows)."""
    libraries = [repo / "port" / "game" / "libc.cpp", HERE / "libs.c"]
    if not app:
        return [*libraries, HERE / "stops.c", HERE / "driver.c"], []
    graphics = [repo / "port" / "graphics" / f"{name}.cpp" for name in ("gs_core", "gs_memory", "gs_mesh", "d3d11_backend", "queued_backend", "vu1_interp")]
    graphics += [repo / "port" / "audio" / f"{name}.cpp" for name in ("mixer", "output")] + [repo / "port" / "video" / "bink.cpp"]
    graphics += [repo / "port" / "input" / f"{name}.cpp" for name in ("pad", "pad_sources", "players")]
    graphics += [repo / "port" / "textures" / f"{name}.cpp" for name in ("images", "packs")]
    graphics += achievements_library(repo)
    data = MAIN / "local-data"
    graphics += vu_translate.generate(repo / "local-data" / "build" / "vu", data / "target/SLUS_213.04", data / "extracted-run1/GAME/DATA/VU.LMP;1")
    return [*sorted((repo / "port" / "app").glob("*.c*")), repo / "port" / "game" / "math.cpp", repo / "port" / "game" / "pose_vu0.cpp", repo / "port" / "game" / "water.cpp", *libraries, *graphics], [*build_port.LIBRARIES, "gdi32", "ole32", "shell32", "user32", "windowscodecs", "winmm"]


SDL_SOURCES = {("app", "window.cpp"), ("audio", "output.cpp"), ("input", "pad_sources.cpp")}


def with_sdl(source, flags):
    """As opções de um arquivo do programa, com as do SDL3 para os que o usam. A versão está no caminho: trocá-la os recompila."""
    return [*flags, *sdl3.FLAGS] if (source.parent.name, source.name) in SDL_SOURCES else flags


def link(repo, out, workers, app):
    if app:
        sdl3.put_dll(out)
    sources = sorted((repo / "decomp" / "src").glob("*.c"))
    own, libraries = program(repo, app)
    everything = [*own, *HERE.glob("*.py"), *sources]
    icon = repo / "port" / "app" / "icon.rc"  # o ícone do programa, o do arquivo e o da janela
    stamp = hashlib.sha1("".join(digest_of(path, repo) for path in everything).encode() + (icon.with_suffix(".ico").read_bytes() if app else b"")).hexdigest()
    done = out / "done.json"
    if done.exists() and (out / "game.exe").exists():
        before = json.loads(done.read_text())
        if before["stamp"] == stamp:
            return out / "game.exe", set(before["natives"]), before["errors"]
    objects = out / "obj"
    shutil.rmtree(objects, ignore_errors=True)
    objects.mkdir(parents=True)
    include = ["-std=gnu99", "-O2", *([GUARD] if GUARDED else []), "-include", str(repo / "decomp" / "include" / "host_check.h")]
    # As bibliotecas nativas testadas valem no lugar do C do jogo.
    vendor = achievements_library(repo) if app else {}
    jobs = [*((s, repo, with_sdl(s, vendor[s] if s in vendor else ["-O2"] if s.suffix == ".c" else FAST if s.parent.name in ("app", "graphics", "audio", "textures", "video") else ["-std=c++20", "-O2"] if s.suffix == ".cpp" else ["-O2"])) for s in own), *((s, repo, [*include, *changed(s, app)]) for s in sources)]
    natives, used, errors = {}, set(ALIASES), {}
    with ThreadPoolExecutor(workers) as pool:
        for source, compiled, error in pool.map(lambda job: compile_one(*job), jobs):
            match = NAME.match(source.stem)
            hooked = app and source not in own and match and int(match[1], 16) in HOOKS
            if match and int(match[1], 16) in natives and not hooked:
                continue
            if error and source in own:
                raise SystemExit(f"{source.name} não compila:\n{error[:3000]}")
            if error:
                errors[source.stem] = next((line for line in error.splitlines() if "error" in line), error[:200])
                continue
            data, defined, names = renamed(compiled.read_bytes())
            natives.update({at: name for at, name in defined.items() if at not in natives})
            used |= names
            (objects / f"{source.stem}.o").write_bytes(data)
    lines = [f".globl {name}\n.set {name}, 0x{at:X}" for name, at in ALIASES.items()]
    for name in sorted(used - set(ALIASES)):
        match = re.match(r"_?(?:D|FUN|func)_([0-9a-fA-F]{6,8})", name)
        if match:
            lines.append(f".globl {name}\n.set {name}, 0x{match[1]}")
    lines += ['.section .rdata,"dr"', ".globl _g_natives", "_g_natives:", *(f".long 0x{at:08x}, {name}" for at, name in sorted(natives.items())), ".long 0,0"]
    # Quem monta os objetos globais, em ordem de endereço, como na lista do jogo: no C, são as funções que só chamam a iniciação de um arquivo.
    makers = sorted(int(NAME.match(path.stem)[1], 16) for path in sources if CONSTRUCTOR.search(path.read_text(encoding="utf-8", errors="replace")))
    lines += [".globl _g_constructors", "_g_constructors:", *(f".long 0x{at:08x}" for at in makers), ".long 0"]
    (out / "symbols.s").write_text("\n".join(lines) + "\n")
    # Pela linha de comando, passaria do limite do Windows.
    resources = []
    if app:
        code, error = run(["zig", "rc", "/fo", str(out / "icon.res"), str(icon)], icon.parent)
        if code:
            raise SystemExit(f"o ícone não compila:\n{error[:3000]}")
        resources = ["icon.res"]
    (out / "link.rsp").write_text(" ".join(["-target", build_port.TARGET, "-O1", "symbols.s", *(f"obj/{p.name}" for p in sorted(objects.glob("*.o"))), *resources,
                                            "-o", "linked.exe", f"-Wl,--image-base={ram_section.LINKED:#x}", "-Wl,--no-dynamicbase", *([f'"{sdl3.LIBRARY.as_posix()}"'] if app else []), *(f"-l{name}" for name in libraries)]))
    code, error = run(["zig", "c++", "@link.rsp"], out)
    if code:
        raise SystemExit("a ligação falhou:\n" + "\n".join(line for line in error.splitlines() if "error" in line)[:3000])
    exe = out / "game.exe"
    ram_section.move(out / "linked.exe", exe)
    done.write_text(json.dumps({"stamp": stamp, "natives": sorted(natives), "errors": errors}))
    return exe, set(natives), errors


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--repo", type=Path, default=ROOT)
    parser.add_argument("--out", type=Path)
    parser.add_argument("--workers", type=int, default=3)
    parser.add_argument("--app", action="store_true", help="o programa do port (port/app), e não a ferramenta de comparação")
    parser.add_argument("--guard", action="store_true", help="confere a pilha em cada função do jogo; use com --out")
    options = parser.parse_args()
    GUARDED = options.guard
    exe, natives, errors = build(options.repo, options.out, options.workers, options.app)
    print(f"{exe}: {len(natives)} funções nativas")
    for name, error in errors.items():
        print(f"  não compila no PC: {name}: {error.split('error: ')[-1]}")
