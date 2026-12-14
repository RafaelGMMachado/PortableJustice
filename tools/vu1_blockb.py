#!/usr/bin/env python3
"""Le o bloco B do microcodigo VU1 (cadeia DMA com VIF MPG em 0x003A0260) do ELF de referencia.

O ELF e somente leitura e fica em `local-data/` (nunca no git). Nenhum byte dele e copiado
para documentos: este modulo so o le em memoria. O parser de cadeia e o de `gfx_census.py`.
"""
from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gfx_census  # noqa: E402

BLOCK_B_START = 0x003A0260
BLOCK_B_INSTRUCTIONS = 1868
BLOCK_B_ENTRIES = 32


class BlockBError(Exception):
    pass


class _ElfWords:
    """Mapeamento endereco virtual -> palavra de 32 bits sobre os segmentos PT_LOAD."""

    def __init__(self, data: bytes):
        if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
            raise BlockBError("o arquivo nao e um ELF32 little-endian")
        phoff, = struct.unpack_from("<I", data, 0x1C)
        phentsize, phnum = struct.unpack_from("<HH", data, 0x2A)
        self.data = data
        self.segments = []
        for i in range(phnum):
            kind, off, vaddr, _paddr, filesz, _memsz, _flags, _align = struct.unpack_from(
                "<8I", data, phoff + i * phentsize)
            if kind == 1:
                self.segments.append((vaddr, off, filesz))

    def get(self, address, default=None):
        for vaddr, off, size in self.segments:
            if vaddr <= address and address + 4 <= vaddr + size:
                return struct.unpack_from("<I", self.data, off + address - vaddr)[0]
        return default

    def __contains__(self, address):
        return self.get(address) is not None

    def __getitem__(self, address):
        value = self.get(address)
        if value is None:
            raise KeyError(address)
        return value


def load_block_b(elf_path):
    """Retorna a lista de (endereco VU em instrucoes, [(lower, upper)...]) do bloco B."""
    try:
        data = Path(elf_path).read_bytes()
    except OSError as error:
        raise BlockBError(f"nao consegui ler o ELF de referencia: {error}") from None
    parsed = gfx_census.parse_chain(_ElfWords(data), BLOCK_B_START)
    if parsed is None:
        raise BlockBError(f"nao ha cadeia DMA com VIF MPG em 0x{BLOCK_B_START:08X}")
    uploads = parsed[1]
    total = sum(len(chunk) for _, chunk in uploads)
    if total != BLOCK_B_INSTRUCTIONS:
        raise BlockBError(f"bloco B com {total} instrucoes, esperado {BLOCK_B_INSTRUCTIONS}")
    return uploads


def flatten(uploads, memory_size=2048):
    """Micromemoria virtual: lista de (lower, upper) ou None onde o bloco nao escreve."""
    memory = [None] * memory_size
    for address, chunk in uploads:
        for i, pair in enumerate(chunk):
            memory[address + i] = pair
    return memory
