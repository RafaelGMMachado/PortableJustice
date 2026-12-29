"""The disc of the Xbox version (JLH_XBOX: the image), read here apart from the port; and small ones, made up, for the errors."""
import os
import struct
from pathlib import Path

IMAGE = Path(os.environ.get("JLH_XBOX", "sem disco de Xbox"))
MAGIC = b"MICROSOFT*XBOX*MEDIA"


def files(image=IMAGE):
    """{path: (where, size)}"""
    out = {}
    with open(image, "rb") as disc:
        def read(at, size):
            disc.seek(at)
            return disc.read(size)

        start = next(s for s in (0, 0x18300000) if read(s + 0x10000, 20) == MAGIC)

        def folder(sector, size, path):
            data = read(start + sector * 2048, size)

            def entry(at):
                left, right, first, length, kind, name = struct.unpack_from("<HHIIBB", data, at)
                name = path + data[at + 14:at + 14 + name].decode("latin-1")
                if kind & 0x10:
                    folder(first, length, name + "/")
                else:
                    out[name.lower()] = (start + first * 2048, length)
                for side in (left, right):
                    if side:
                        entry(side * 4)

            entry(0)

        folder(*struct.unpack("<II", read(start + 0x10014, 8)), "")
    return out


def extract(name, to, image=IMAGE):
    at, size = files(image)[name]
    with open(image, "rb") as disc:
        disc.seek(at)
        to.write_bytes(disc.read(size))
    return to


def made_up(movies, start=0):
    """An image with these files, {name: bytes}, in the folder res; the entries form a list to the right."""
    def folder(entries):
        rows, at = [], 0
        for i, (name, sector, size, kind) in enumerate(entries):
            length = (14 + len(name) + 3) // 4 * 4
            rows.append(struct.pack("<HHIIBB", 0, (at + length) // 4 if i + 1 < len(entries) else 0, sector, size, kind, len(name)) + name.encode() + bytes(length - 14 - len(name)))
            at += length
        return b"".join(rows)

    sectors, body, sector = [], b"", 36
    for name, data in movies.items():
        sectors.append((name, sector, len(data), 0))
        data += bytes(-len(data) % 2048)
        body, sector = body + data, sector + len(data) // 2048
    inside = folder(sectors)
    assert len(inside) <= 2048
    root = folder([("default.xbe", 36, 4, 0), ("res", 34, len(inside), 0x10)])
    head = MAGIC + struct.pack("<II", 33, len(root))
    return bytes(start + 32 * 2048) + head.ljust(2048, b"\0") + root.ljust(2048, b"\0") + inside.ljust(4096, b"\0") + body
