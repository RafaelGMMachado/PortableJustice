#!/usr/bin/env python3
"""O SDL3 que o port usa na janela, no teclado, nos controles e no som.

    python tools/sdl3.py      # baixa, se ainda não estiver aqui, e diz onde ficou

É o pacote oficial para mingw, sempre na mesma versão e conferido pelo SHA-256. Fica em local-data/tools, fora do Git; build_port.py e
game_image/build.py o pedem sozinhos. O programa precisa de SDL3.dll ao lado dele.
"""
import hashlib
import io
import os
import shutil
import tarfile
import tempfile
import urllib.request
from pathlib import Path

VERSION = "3.4.22"
SHA256 = "ae41d22d9ce52214e9d691415caaa1205d9e3eedd0a903a87b0202dba73975c0"
URL = f"https://github.com/libsdl-org/SDL/releases/download/release-{VERSION}/SDL3-devel-{VERSION}-mingw.tar.gz"
TOOLS = Path(__file__).resolve().parents[1] / "local-data" / "tools"
FOLDER = TOOLS / f"SDL3-{VERSION}"
TARGET = FOLDER / "i686-w64-mingw32"  # o port é de 32 bits
DLL = TARGET / "bin" / "SDL3.dll"
LIBRARY = TARGET / "lib" / "libSDL3.dll.a"
LICENSE = FOLDER / "LICENSE.txt"
FLAGS = ["-isystem", str(TARGET / "include"), "-DSDL_MAIN_HANDLED"]  # main() é o do port


def fetch() -> Path:
    if FOLDER.exists():
        return FOLDER
    TOOLS.mkdir(parents=True, exist_ok=True)
    with urllib.request.urlopen(URL, timeout=60) as answer:
        data = answer.read()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise SystemExit(f"{URL}: o SHA-256 não é o esperado")
    with tempfile.TemporaryDirectory(dir=TOOLS) as tmp:
        with tarfile.open(fileobj=io.BytesIO(data)) as archive:
            archive.extractall(tmp, **({"filter": "data"} if hasattr(tarfile, "data_filter") else {}))  # o conteúdo já foi conferido pelo SHA-256
        try:
            os.rename(Path(tmp) / FOLDER.name, FOLDER)
        except OSError:  # outro processo chegou antes
            if not FOLDER.exists():
                raise
    return FOLDER


def put_dll(folder: Path) -> None:
    """SDL3.dll ao lado de um programa montado."""
    fetch()
    target = Path(folder) / DLL.name
    if target.exists() and target.read_bytes() == DLL.read_bytes():
        return
    part = target.with_name(f"{DLL.name}.{os.getpid()}.part")
    shutil.copyfile(DLL, part)
    os.replace(part, target)


if __name__ == "__main__":
    print(fetch())
