#!/usr/bin/env python3
"""RGB images for the GS replay tools: binary PPM in and out, PNG out. Standard library only."""
from __future__ import annotations

import struct
import zlib
from pathlib import Path


def read_ppm(path) -> tuple[int, int, bytes]:
    data = Path(path).read_bytes()
    parts = data.split(b"\n", 3)
    if len(parts) != 4 or parts[0] != b"P6" or parts[2] != b"255":
        raise ValueError(f"{path}: não é um PPM P6 como o gravado pelo gs_replay")
    width, height = map(int, parts[1].split())
    if len(parts[3]) != width * height * 3:
        raise ValueError(f"{path}: PPM truncado")
    return width, height, parts[3]


def write(path, width: int, height: int, rgb: bytes) -> None:
    """PNG if the name ends in .png, PPM otherwise."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.suffix.lower() != ".png":
        path.write_bytes(b"P6\n%d %d\n255\n" % (width, height) + rgb)
        return

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    rows = b"".join(b"\0" + rgb[y * width * 3:(y + 1) * width * 3] for y in range(height))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
                     + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))
