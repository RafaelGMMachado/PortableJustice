#!/usr/bin/env python3
"""Puts together the folder of the game to take to another PC: the program, the importer of saves and, by default, the files of the disc.

    python tools/package.py [--out FOLDER] [--disc FOLDER | --no-disc]
    python tools/package.py --release 1.0.0    # the .zip of a version, with nothing from the disc, in local-data/package

Running it again updates the programs and the files of the disc. In a folder already in use, its settings, controls and saves stay as they are.
The files of the disc belong to the owner of the game: a package that has them is not to be shared.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools" / "game_image")]
import build  # noqa: E402
import build_port  # noqa: E402
import sdl3  # noqa: E402

GAME, IMPORTER, PACKER = "PortableJustice.exe", "ImportSaves.exe", "CreateTexturePack.exe"
DISC = ("SLUS_213.04;1", "SYSTEM.CNF;1", "GAME")
OLD = ("controles_padrao.cfg", "LICENCAS-DE-TERCEIROS.txt", "languages/portugues.txt")  # o que o pacote trazia com outro nome

README = """PORTABLE JUSTICE
O Justice League Heroes de PlayStation 2 no PC, sem ligação oficial

Para jogar, abra "PortableJustice.exe".
Precisa do Windows 10 ou 11 e de uma placa de vídeo com DirectX 11. Não é preciso instalar nada.

Deixe a pasta num lugar em que você possa gravar, como Documentos ou outro disco (Arquivos de Programas não serve).

OPÇÕES
No jogo: Options (imagem, som, controles e idioma). Quase todas estão também em recompdata\\settings.txt, que o jogo cria.
Alt+Enter ou F11 troca entre tela cheia e janela.

SAVES
Ficam em "recompdata\\saves". Tudo o que o jogo grava fica na pasta "recompdata"; o que uma versão anterior deixou fora dela é copiado para lá. Para levar o progresso a outro PC, copie a pasta inteira do jogo ou só essa.
A cada gravação, o jogo guarda os saves como estavam antes em "recompdata\\saves\\backup"; ficam as 20 cópias mais novas. Para voltar a uma delas,
feche o jogo e arraste a pasta da cópia para cima de "ImportSaves.exe".
Para trazer um save do PCSX2, feche o jogo e arraste o cartão de memória (arquivo .ps2) para cima de "ImportSaves.exe".
O cartão não é alterado, e os saves que já estavam aqui são copiados antes para "recompdata\\saves\\backup".

PACOTES DE TEXTURAS
Ponha a pasta do pacote dentro da pasta "recompdata\\textures", e abra o jogo. Para fazer um, arraste a pasta com as suas imagens PNG para
cima de "CreateTexturePack.exe". O guia está no código-fonte, em port/textures.

ARQUIVOS DO JOGO
{disc}

SE ALGO DER ERRADO
O jogo mostra um aviso, e os detalhes ficam em game.log, os dois em inglês.
O Windows pode avisar que não conhece o programa, porque ele não tem assinatura digital.

SOBRE
Projeto de fãs, sem ligação com os donos do jogo, dos personagens ou do console. É preciso ter a sua própria cópia do jogo.
Licença GPL-3.0 (LICENSE.txt); as partes de terceiros estão em THIRD-PARTY-LICENSES.txt.
Código-fonte: {source}
"""
README_ENGLISH = """PORTABLE JUSTICE
An unofficial PC port of Justice League Heroes

To play, open "PortableJustice.exe".
It needs Windows 10 or 11 and a graphics card with DirectX 11. There is nothing to install.

Keep the folder where you can write files, such as Documents or another drive (not Program Files).

GAME FILES
{disc}

OPTIONS
In the game: Options (picture, sound, controls and language). Most of them are also in recompdata\\settings.txt, which the game creates.
Alt+Enter or F11 switches between full screen and window.

SAVES
They are in "recompdata\\saves". Everything the game writes is in the "recompdata" folder; what an older version left outside of it is copied there. To take your progress to another PC, copy the whole game folder or just that one.
Each time the game saves, it keeps the saves as they were before in "recompdata\\saves\\backup"; the 20 newest copies stay. To go back to one,
close the game and drag the folder of the copy onto "ImportSaves.exe".
To bring a save from PCSX2, close the game and drag the memory card (.ps2 file) onto "ImportSaves.exe".
The card is not changed, and the saves already here are first copied to "recompdata\\saves\\backup".

TEXTURE PACKS
Put the folder of the pack inside the "recompdata\\textures" folder, and open the game. To make one, drag the folder with your PNG
images onto "CreateTexturePack.exe". The guide is in the source code, in port/textures.

IF SOMETHING GOES WRONG
The game shows a message, and the details are in game.log.
Windows may warn that it does not know the program, because it has no digital signature.

ABOUT
A fan project, not affiliated with the owners of the game, its characters or the console. You need your own copy of the game.
GPL-3.0 license (LICENSE.txt); third-party parts are in THIRD-PARTY-LICENSES.txt.
Source code: {source}
"""
WITH_DISC = 'Ficam na pasta "disc". São do seu disco: não distribua esta pasta.'
WITHOUT_DISC = """Este pacote não tem os arquivos do disco. Abra o jogo uma vez e escreva, na linha "game =" de recompdata\\settings.txt, onde está a imagem do
seu disco (.iso): o de PlayStation 2 (versão americana, SLUS-21304) ou o de Xbox. Um deles basta. No RecompLauncher, é só escolher
a imagem. Com o de PlayStation 2, também dá para criar aqui uma pasta "disc" com a pasta GAME e o arquivo SLUS_213.04 dele.
Opcional: na linha "psp =", a imagem do seu disco da versão de PSP põe a Supergirl e a Canário Negro à venda na loja do jogo, três
fases a mais na história e quatro desafios. Na linha "xbox =", a do seu disco da versão de Xbox troca os vídeos pelos dela, que têm mais qualidade."""
WITH_DISC_ENGLISH = 'They are in the "disc" folder. They come from your disc: do not share this folder.'
WITHOUT_DISC_ENGLISH = """This package does not have the files of the disc. Open the game once and write, in the "game =" line of recompdata\\settings.txt, where the image
of your own disc (.iso) is: the PlayStation 2 one (USA version, SLUS-21304) or the Xbox one. One of them is enough. In RecompLauncher,
just pick the image. With the PlayStation 2 one, you can also create a folder named "disc" in here with its GAME folder and SLUS_213.04 file.
Optional: in the "psp =" line, the image of your own disc of the PSP version puts Supergirl and Black Canary on sale in the shop of the game,
and adds three levels to the story and four challenge missions. In the "xbox =" line, the image of your own disc of the Xbox version plays its movies, which have a better picture."""
FFMPEG = """The video decoder (port/video in the source code) follows FFmpeg's libavcodec/bink.c, binkdsp.c, binkaudio.c and binkdata.h, rewritten.
Copyright (c) 2009 Konstantin Shishkov
Copyright (c) 2011 Peter Ross
Copyright (c) 2007-2011 Peter Ross and Daniel Verkamp (audio)
FFmpeg offers them under the GNU LGPL, version 2.1 or later. Here they are under the GNU GPL, version 3 (LICENSE.txt), as the LGPL allows."""


def notices():
    """As licenças do que vai dentro dos programas, inclusive a parte do compilador."""
    library, zig = ROOT / "third_party" / "recomp-achievements", compiler_library()
    sdl3.fetch()
    parts = [("SDL", sdl3.LICENSE), ("Recomp Achievements", library / "LICENSE"), ("rcheevos", library / "rcheevos" / "LICENSE"), ("cJSON", library / "cjson" / "LICENSE"),
             ("LLVM libc++, libc++abi, libunwind, compiler-rt", zig / "libcxx" / "LICENSE.TXT"), ("Zig", zig.parent / "LICENSE"), ("mingw-w64", zig / "libc" / "mingw" / "COPYING")]
    texts = [("FFmpeg", FFMPEG), *((name, path.read_text(encoding="utf-8")) for name, path in parts)]
    return "\n\n".join(f"{name}\n{'=' * len(name)}\n\n{text.strip()}\n" for name, text in texts)


def compiler_library():
    text = subprocess.run([build_port.compiler(), "env"], capture_output=True, text=True, encoding="utf-8", check=True).stdout
    return Path(re.search(r'"?\.?lib_dir"?\s*[:=]\s*"([^"]+)"', text)[1].replace("\\\\", "\\"))


def copy(source, target):
    """Copia o que mudou; o arquivo novo só toma o lugar do antigo depois de completo."""
    if source.is_dir():
        target.mkdir(parents=True, exist_ok=True)
        return sum(copy(item, target / item.name) for item in sorted(source.iterdir()))
    if target.exists():
        a, b = source.stat(), target.stat()
        if a.st_size == b.st_size and abs(a.st_mtime - b.st_mtime) < 2:
            return 0
    part = target.with_name(target.name + ".part")
    shutil.copy2(source, part)
    os.replace(part, target)
    return 1


def package(out, disc, game, importer, packer):
    """`disc`: a pasta com os arquivos do disco, ou None."""
    if disc:
        missing = [name for name in DISC if not (disc / name).exists()]
        if missing:
            raise SystemExit(f"missing in {disc}: {', '.join(missing)}")
    out.mkdir(parents=True, exist_ok=True)
    # Uma pasta de antes, com nomes em português. O que é do jogador (configuração, controles, conquistas), o jogo mesmo passa para os nomes novos.
    for name in OLD:
        (out / name).unlink(missing_ok=True)
    if (out / "disco").is_dir() and not (out / "disc").exists():
        (out / "disco").rename(out / "disc")
    copy(game, out / GAME)
    copy(importer, out / IMPORTER)
    copy(packer, out / PACKER)
    sdl3.put_dll(out)
    copy(ROOT / "port" / "input" / "controls_default.cfg", out / "default_controls.cfg")
    copy(ROOT / "port" / "languages", out / "languages")  # as traduções que o disco não traz
    copy(ROOT / "LICENSE", out / "LICENSE.txt")
    (out / "THIRD-PARTY-LICENSES.txt").write_text(notices(), encoding="utf-8")
    copy(ROOT / "recomplauncher.json", out / "recomplauncher.json")  # em toda versão, ao lado do programa
    there = disc or (out / "disc" / "GAME").exists()
    source = "https://github.com/" + json.loads((ROOT / "recomplauncher.json").read_text(encoding="utf-8"))["repo"]
    (out / "LEIA-ME.txt").write_text(README.format(disc=WITH_DISC if there else WITHOUT_DISC, source=source), encoding="utf-8")
    (out / "README.txt").write_text(README_ENGLISH.format(disc=WITH_DISC_ENGLISH if there else WITHOUT_DISC_ENGLISH, source=source), encoding="utf-8")
    if disc:
        (out / "disc").mkdir(exist_ok=True)
        for name in DISC:
            copy(disc / name, out / "disc" / name)
    return out


def release(folder, version, game, importer, packer):
    """O .zip de uma versão: os programas e o que vem com eles, montados do zero, sem nada do disco nem do usuário."""
    if not re.fullmatch(r"\d+\.\d+\.\d+", version):
        raise SystemExit(f"the version is like 1.0.0, not {version}")
    folder.mkdir(parents=True, exist_ok=True)
    target = folder / f"PortableJustice-v{version}-Windows-x64.zip"
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        files = package(Path(tmp) / "game", None, game, importer, packer)
        with zipfile.ZipFile(Path(tmp) / "zip", "w", zipfile.ZIP_DEFLATED) as out:
            for path in sorted(files.rglob("*")):
                if path.is_file():
                    out.write(path, path.relative_to(files).as_posix())
        os.replace(Path(tmp) / "zip", target)
    return target


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, default=ROOT / "local-data" / "package" / "PortableJustice")
    parser.add_argument("--disc", type=Path, default=ROOT / "local-data" / "extracted-run1")
    parser.add_argument("--no-disc", action="store_true", help="without the files of the disc: each person adds their own")
    parser.add_argument("--release", metavar="VERSION")
    parser.add_argument("--workers", type=int, default=3)
    options = parser.parse_args()
    # Numa pasta própria: o jogo que está em uso, em game-app, não é trocado.
    exe = build.build(ROOT, ROOT / "local-data" / "build" / "game-package", options.workers, True)[0]
    importer, packer = (build_port.build_tool(name) for name in ("import_tool", "pack_tool"))
    if options.release:
        print(release(ROOT / "local-data" / "package", options.release, exe, importer, packer))
        raise SystemExit
    done = package(options.out.resolve(), None if options.no_disc else options.disc.resolve(), exe, importer, packer)
    size = sum(path.stat().st_size for path in done.rglob("*") if path.is_file())
    print(f"{done}: {size / 2**30:.1f} GB")
