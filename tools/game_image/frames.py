#!/usr/bin/env python3
"""Roda quadros do jogo no C nativo, a partir da memória de um savestate, e guarda as imagens.

    python tools/game_image/frames.py [--state N] [--frames 60] [--every 10] [--out PASTA]

As imagens e o estado contêm material do jogo: ficam em local-data, fora do git.
"""
import argparse
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent), str(HERE.parents[1] / "tests")]
import build  # noqa: E402
import compare  # noqa: E402
import p2s_reader  # noqa: E402

VIF = ("CYCLE", "MODE", "MASK", "ITOPS", "BASE", "OFST", "TOPS", "ITOP", "TOP", "STAT", "R0", "R1", "R2", "R3", "C0", "C1", "C2", "C3")


def write_state(number, path):
    save = p2s_reader.Savestate(compare.states()[number])
    ram, _ = compare.load(number)
    vu, vif = save.vu1_regs(), save.vif1_regs()
    registers = struct.pack("<128I", *(value for one in vu["vf"] for value in one)) + struct.pack("<32I", *vu["vi"]) + struct.pack("<4I", *vu["acc"])
    with open(path, "wb") as file:
        for part in (b"JLHS" + struct.pack("<I", 1), memoryview(ram)[0x00100000:0x02000000], save.read(p2s_reader.ENTRY_SCRATCH), save.vu1_micro(),
                     save.vu1_data(), registers, struct.pack(f"<{len(VIF)}I", *(vif[name] for name in VIF)), save.read(p2s_reader.ENTRY_GS)):
            file.write(part)


def write_sound(number, path):
    """A memória do chip de som (depois da identificação e dos registradores) e a do processador que cuida dele."""
    save = p2s_reader.Savestate(compare.states()[number])
    path.write_bytes(save.read("SPU2.bin")[0x10004:0x210004] + save.read("iopMemory.bin"))


def explain(text, exe):
    """Troca os endereços de uma queda pelos nomes das funções."""
    import re
    import symbols
    name = symbols.load(exe.parent / "linked.pdb")
    return "\n".join(re.sub(r"\b2[0-9a-f]{6}\b", lambda m: name(int(m[0], 16)) or m[0], line) if line.startswith(("queda", "preso", "escrita", "quadro")) else line
                     for line in text.splitlines())


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--state", type=int, default=0)
    parser.add_argument("--frames", type=int, default=60)
    parser.add_argument("--every", type=int, default=10)
    parser.add_argument("--out", type=Path, default=build.MAIN / "local-data" / "build" / "game-app" / "frames")
    options = parser.parse_args()
    exe, _, _ = build.build(app=True)
    folder = options.out / str(options.state)
    folder.mkdir(parents=True, exist_ok=True)
    state = folder / "state.bin"
    if not state.exists():
        write_state(options.state, state)
    sound = folder / "state.bin.sound"
    if not sound.exists():
        write_sound(options.state, sound)
    done = subprocess.run([str(exe), str(state), "--frames", str(options.frames), "--every", str(options.every), "--picture", str(folder / "q")],
                          capture_output=True, text=True, errors="replace")
    print(done.stdout + explain(done.stderr, exe))
    from PIL import Image
    for picture in folder.glob("*.ppm"):
        Image.open(picture).save(picture.with_suffix(".png"))
        picture.unlink()
    return done.returncode


if __name__ == "__main__":
    sys.exit(main())
