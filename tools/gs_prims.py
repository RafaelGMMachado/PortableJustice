#!/usr/bin/env python3
"""Per-primitive list of a GS dump: what was drawn, where (screen pixels), with which texture.

`gsdump_stats` only counts primitives. The menu analysis (tools/gs_menu.py) needs the geometry of each
one, so this module decodes the vertex registers too (PACKED and A+D forms) and records, for every
drawn primitive, the bounding box in framebuffer pixels (XYOFFSET removed), the framebuffer base, the
texture (TEX0 fields) and the blend/test setup. Layouts follow public community documentation (ps2tek).

Limits (same as gsdump_stats): the GS state at the start of the dump is not decoded, so a primitive that
uses a register not written inside the dump has `None` there. Triangles are boxed by their vertices.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gsdump  # noqa: E402
import gsdump_stats  # noqa: E402

bits = gsdump_stats.bits
KINDS = gsdump_stats.PRIMITIVES
MASK64 = (1 << 64) - 1


def _float(word: int) -> float:
    return struct.unpack("<f", struct.pack("<I", word & 0xFFFFFFFF))[0]


class PrimGs(gsdump_stats.Gs):
    """gsdump_stats.Gs that also keeps the vertex queue and appends one record per drawn primitive."""

    def __init__(self):
        super().__init__()
        self.prims = []
        self.vsync = 0
        self.uv = (0, 0)
        self.st = (0.0, 0.0)
        self.rgba = (0, 0, 0, 0)
        self.offset = {0: (0, 0), 1: (0, 0)}
        self.vertices = []

    def seed(self, state: bytes) -> None:
        """Loads the GS state saved at the start of the dump (layout as read by port/graphics/gs_replay.cpp)."""
        u64 = lambda at: int.from_bytes(state[at:at + 8], "little")  # noqa: E731
        self.prmodecont = u64(12) & 1
        self.prim, self.prmode = u64(4) & 0x7FF, u64(4) & 0x7F8
        for i in range(2):
            base = 124 + 96 * i
            for field, address in enumerate((0x18, 0x06, 0x14, None, None, None, 0x40, 0x42, 0x47, None, 0x4C, 0x4E)):
                if address is not None:
                    self.write(address + i, u64(base + 8 * field))
        self.vertices.clear()

    def destination(self):
        """(dbp, dpsm, rrw, rrh) of the host->local transfer in progress, from BITBLTBUF/TRXREG."""
        blit, reg = self.registers.get(0x50), self.registers.get(0x52)
        if blit is None or reg is None:
            return None
        return {"dbp": bits(blit, 32, 14), "psm": gsdump_stats.psm_name(bits(blit, 56, 6)),
                "largura": bits(reg, 0, 12), "altura": bits(reg, 32, 12)}

    def write(self, address, value):
        if address == 0x01:
            self.rgba = tuple(bits(value, 8 * i, 8) for i in range(4))
        elif address == 0x02:
            self.st = (_float(value), _float(value >> 32))
        elif address == 0x03:
            self.uv = (bits(value, 0, 14), bits(value, 16, 14))
        elif address == 0x52:
            self.registers[0x52] = value
        elif address in (0x14, 0x15):
            self.context["tex1", address - 0x14] = value
        elif address in (0x18, 0x19):
            self.offset[address - 0x18] = (bits(value, 0, 16), bits(value, 32, 16))
        elif address in (0x04, 0x05, 0x0C, 0x0D):
            self.vertices.append((bits(value, 0, 16), bits(value, 16, 16), self.uv, self.rgba))
            del self.vertices[:-3]
        super().write(address, value)

    def draw(self, kind):
        super().draw(kind)
        attributes = self.prim if self.prmodecont else self.prmode
        context = bits(attributes, 9, 1)
        need = gsdump_stats.VERTICES[kind]
        vertices = self.vertices[-need:]
        ox, oy = self.offset[context]
        xs = [(v[0] - ox) / 16 for v in vertices]
        ys = [(v[1] - oy) / 16 for v in vertices]
        frame = self.context.get(("frame", context))
        tex0 = self.context.get(("tex0", context)) if bits(attributes, 4, 1) else None
        tex1 = self.context.get(("tex1", context), 0)
        record = {"n": len(self.prims), "vsync": self.vsync, "tipo": KINDS[kind],
                  "x0": min(xs), "y0": min(ys), "x1": max(xs), "y1": max(ys),
                  "quadro": None if frame is None else
                  {"base": bits(frame, 0, 9) * 32, "largura": bits(frame, 16, 6) * 64,
                   "psm": gsdump_stats.psm_name(bits(frame, 24, 6)), "mascara": bits(frame, 32, 32)},
                  "textura": None if tex0 is None else
                  {"base": bits(tex0, 0, 14), "largura": bits(tex0, 14, 6) * 64,
                   "psm": gsdump_stats.psm_name(bits(tex0, 20, 6)), "tw": 1 << bits(tex0, 26, 4),
                   "th": 1 << bits(tex0, 30, 4), "tcc": bits(tex0, 34, 1), "tfx": bits(tex0, 35, 2),
                   "clut_base": bits(tex0, 37, 14) * 64,
                   "mmag": bits(tex1, 5, 1), "mmin": bits(tex1, 6, 3)},
                  "uv": None if tex0 is None or not bits(attributes, 8, 1) else
                  [min(v[2][0] for v in vertices) / 16, min(v[2][1] for v in vertices) / 16,
                   max(v[2][0] for v in vertices) / 16, max(v[2][1] for v in vertices) / 16],
                  "alfa": bool(bits(attributes, 6, 1)), "cor": list(vertices[-1][3])}
        self.prims.append(record)


class PrimPath(gsdump_stats.GifPath):
    """GifPath that hands the vertex registers to PrimGs in their register layout (PACKED differs) and
    remembers where the IMAGE (upload) data of each packet lies."""

    def __init__(self, gs):
        super().__init__(gs)
        self.runs = []  # {"pacote", "inicio", "tamanho", "destino"} of consecutive IMAGE quadwords
        self.where = (None, 0)

    def feed(self, data, packet=None):
        joined = self.pending + data
        lead = len(self.pending)
        end = len(joined) - len(joined) % 16
        for offset in range(0, end, 16):
            self.where = (packet, offset - lead)
            self.quadword(int.from_bytes(joined[offset:offset + 16], "little"))
        self.pending = joined[end:]

    def quadword(self, value):
        if self.loops and self.mode == gsdump_stats.IMAGE and self.where[1] >= 0:
            packet, offset = self.where
            run = self.runs[-1] if self.runs else None
            if run and run["pacote"] == packet and run["inicio"] + run["tamanho"] == offset:
                run["tamanho"] += 16
            else:
                self.runs.append({"pacote": packet, "inicio": offset, "tamanho": 16, "destino": self.gs.destination()})
        super().quadword(value)

    def packed(self, register, value):
        gs = self.gs
        if register == 0x01:  # RGBAQ: one byte per channel at bits 0, 32, 64, 96
            gs.write(0x01, sum(bits(value, 32 * i, 8) << (8 * i) for i in range(4)))
        elif register == 0x02:  # ST: S and T, 32-bit floats
            gs.write(0x02, value & MASK64)
        elif register == 0x03:  # UV: U 14 bits at 0, V 14 bits at 32
            gs.write(0x03, bits(value, 0, 14) | bits(value, 32, 14) << 16)
        elif register in (0x04, 0x05):  # XYZF2/XYZ2: X at 0, Y at 32; ADC (bit 111) turns the kick off
            word = bits(value, 0, 16) | bits(value, 32, 16) << 16
            gs.write(register + 8 if bits(value, 111, 1) else register, word)
        else:
            super().packed(register, value)


class Analysis:
    """What `analyze` found: the primitives and the host->local uploads (runs of IMAGE data)."""

    def __init__(self, prims, runs):
        self.prims, self.runs = prims, runs


def analyze(dump: gsdump.GsDump, last_vsync: int | None = None) -> Analysis:
    """Primitives and uploads of the dump; with `last_vsync` it stops at the first packet after that many
    VSync (a quick look at the first intervals of a heavy dump)."""
    gs = PrimGs()
    gs.seed(dump.state)
    paths, runs = {}, []
    for index, packet in enumerate(dump.packets):
        if last_vsync is not None and gs.vsync > last_vsync:
            break
        if packet.kind == gsdump.TRANSFER:
            path = paths.setdefault(packet.value, PrimPath(gs))
            path.feed(packet.data, index)
        elif packet.kind == gsdump.VSYNC:
            gs.vsync += 1
    for path in paths.values():
        runs += path.runs
    return Analysis(gs.prims, sorted(runs, key=lambda run: (run["pacote"], run["inicio"])))


def primitives(dump: gsdump.GsDump) -> list[dict]:
    """Every drawn primitive of the dump in order, with the VSync (count of VSync packets before it)."""
    return analyze(dump).prims


def main(argv=None) -> int:
    import argparse
    import json
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("dump", type=Path)
    args = parser.parse_args(argv)
    try:
        print(json.dumps(primitives(gsdump.load(args.dump)), indent=1, ensure_ascii=False))
    except gsdump.DumpError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
