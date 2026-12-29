"""De um endereço do executável para o nome da função, pelo .pdb da ligação."""
import bisect
import struct

import ram_section

PUBLIC = 0x110E
FUNCTIONS = (0x110F, 0x1110, 0x1146, 0x1147)  # S_LPROC32, S_GPROC32 e as versões _ID


class Pdb:
    """Os fluxos de um .pdb (formato MSF 7.00)."""

    def __init__(self, path):
        self.data = path.read_bytes()
        self.block, _, _, size, _, where = struct.unpack_from("<6I", self.data, 32)
        directory = self._join(struct.unpack_from(f"<{self._blocks(size)}I", self.data, where * self.block), size)
        count = struct.unpack_from("<I", directory)[0]
        self.sizes = [0 if size == 0xFFFFFFFF else size for size in struct.unpack_from(f"<{count}I", directory, 4)]
        self.places, at = [], 4 + 4 * count
        for size in self.sizes:
            blocks = self._blocks(size)
            self.places.append(struct.unpack_from(f"<{blocks}I", directory, at))
            at += 4 * blocks

    def _blocks(self, size):
        return (size + self.block - 1) // self.block

    def _join(self, blocks, size):
        return b"".join(self.data[at * self.block:(at + 1) * self.block] for at in blocks)[:size]

    def stream(self, index):
        return self._join(self.places[index], self.sizes[index])


def records(data, at, end):
    while at + 4 <= end:
        length, kind = struct.unpack_from("<2H", data, at)
        yield kind, at + 4
        at += length + 2


def text(data, at):
    return data[at:data.index(b"\0", at)].decode(errors="replace")


def functions(pdb):
    """(seção, deslocamento, nome) de cada função, também das internas de um arquivo."""
    debug = pdb.stream(3)
    public = pdb.stream(struct.unpack_from("<H", debug, 20)[0])
    for kind, at in records(public, 0, len(public)):
        if kind == PUBLIC:
            _, offset, section = struct.unpack_from("<2IH", public, at)
            yield section, offset, text(public, at + 10)
    at, end = 64, 64 + struct.unpack_from("<I", debug, 24)[0]
    while at < end:
        stream, size = struct.unpack_from("<HI", debug, at + 34)
        at = debug.index(b"\0", debug.index(b"\0", at + 64) + 1) + 1
        at += -at % 4
        if stream != 0xFFFF:
            module = pdb.stream(stream)
            for kind, place in records(module, 4, size):
                if kind in FUNCTIONS:
                    offset, section = struct.unpack_from("<IH", module, place + 28)
                    yield section, offset, text(module, place + 35)


def load(path):
    """Uma função: endereço -> nome, ou None. O endereço é o do programa pronto, igual ao da ligação."""
    exe = path.with_suffix(".exe").read_bytes()
    header = struct.unpack_from("<I", exe, 0x3C)[0]
    count, optional = struct.unpack_from("<H", exe, header + 6)[0], struct.unpack_from("<H", exe, header + 20)[0]
    sections = [struct.unpack_from("<2I", exe, header + 24 + optional + 40 * i + 8) for i in range(count)]
    found = {}
    for section, offset, name in functions(Pdb(path)):
        if 0 < section <= count:
            found[ram_section.LINKED + sections[section - 1][1] + offset] = name
    places = sorted(found)

    def name(at):
        index = bisect.bisect_right(places, at) - 1
        inside = any(ram_section.LINKED + start <= at < ram_section.LINKED + start + size for size, start in sections)
        return found[places[index]] if index >= 0 and inside else None
    return name
