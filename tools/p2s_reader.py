#!/usr/bin/env python3
"""Leitor de savestates `.p2s` do PCSX2 (somente leitura).

FATO verificado nos 10 savestates do projeto: o `.p2s` e um zip cujas entradas usam o metodo 0
(armazenado) ou o 93 (Zstandard). O `zipfile` da biblioteca padrao nao le o metodo 93, entao este
leitor abre o zip com `zipfile` (so para o indice), le os bytes brutos de cada entrada pelo
cabecalho local e descomprime o metodo 93 com o modulo `zstandard`, se ele estiver instalado
(se nao estiver, a mensagem de erro diz isso). Os metodos 0 e 8 nao precisam de nada alem da
biblioteca padrao.

A versao do PCSX2 esta FIXADA em 2.9.131.0: savestates ficam invalidos apos atualizacao do
emulador. O formato aqui descrito vale para essa versao; nao assuma que vale para outra.

Nada e escrito em `local-data/`: `extract` recusa destinos dentro dele.
"""
from __future__ import annotations

import argparse
import struct
import sys
import zipfile
import zlib
from pathlib import Path

PCSX2_VERSION = "2.9.131.0"

ENTRY_VERSION = "PCSX2 Savestate Version.id"
ENTRY_INTERNAL = "PCSX2 Internal Structures.dat"
ENTRY_EE_RAM = "eeMemory.bin"
ENTRY_HWREGS = "eeHwRegs.bin"
ENTRY_SCRATCH = "Scratchpad.bin"
ENTRY_VU1_MICRO = "vu1MicroMem.bin"
ENTRY_VU1_DATA = "vu1Memory.bin"
ENTRY_VU0_MICRO = "vu0MicroMem.bin"
ENTRY_VU0_DATA = "vu0Memory.bin"
ENTRY_GS = "GS.bin"

# Tamanhos esperados (FATO medido nos savestates da versao fixada).
EXPECTED_SIZE = {ENTRY_EE_RAM: 32 << 20, ENTRY_HWREGS: 64 << 10, ENTRY_SCRATCH: 16 << 10,
                 ENTRY_VU1_MICRO: 16 << 10, ENTRY_VU1_DATA: 16 << 10,
                 ENTRY_VU0_MICRO: 4 << 10, ENTRY_VU0_DATA: 4 << 10}

COMPRESSION_ZSTD = 93
VU_REGS_TAG = b"vuMicroRegs"
VU1_VF_FROM_TAG = 0x652
VF0 = struct.pack("<4I", 0, 0, 0, 0x3F800000)

# Registradores do VIF1 (0x10003C00..) e do canal DMA 1 (0x10009000..), documentacao publica (ps2tek).
VIF1_BASE = 0x10003C00
VIF1_REGS = {"STAT": 0x00, "FBRST": 0x10, "ERR": 0x20, "MARK": 0x30, "CYCLE": 0x40, "MODE": 0x50,
             "NUM": 0x60, "MASK": 0x70, "CODE": 0x80, "ITOPS": 0x90, "BASE": 0xA0, "OFST": 0xB0,
             "TOPS": 0xC0, "ITOP": 0xD0, "TOP": 0xE0,
             "R0": 0x100, "R1": 0x110, "R2": 0x120, "R3": 0x130,
             "C0": 0x200, "C1": 0x210, "C2": 0x220, "C3": 0x230}
DMA1_BASE = 0x10009000
DMA1_REGS = {"CHCR": 0x00, "MADR": 0x10, "QWC": 0x20, "TADR": 0x30, "ASR0": 0x40, "ASR1": 0x50, "SADR": 0x80}
DMAC_REGS = {"D_CTRL": 0x1000E000, "D_STAT": 0x1000E010, "D_PCR": 0x1000E020, "D_SQWC": 0x1000E030,
             "D_RBSR": 0x1000E040, "D_RBOR": 0x1000E050, "D_STADR": 0x1000E060}


class P2sError(Exception):
    """Erro de leitura do savestate, com mensagem pronta para o usuario."""


def _is_under(path: Path, parent_name: str) -> bool:
    return parent_name in [p.lower() for p in path.resolve().parts]


class Savestate:
    def __init__(self, path):
        self.path = Path(path)
        try:
            self._zip = zipfile.ZipFile(self.path)
        except FileNotFoundError:
            raise P2sError(f"savestate nao encontrado: {self.path}") from None
        except zipfile.BadZipFile as error:
            raise P2sError(f"{self.path.name}: nao e um zip valido ({error}); "
                           f"esperado savestate .p2s do PCSX2 {PCSX2_VERSION}") from None
        self._infos = {info.filename: info for info in self._zip.infolist()}
        self._cache: dict[str, bytes] = {}

    # --- zip -------------------------------------------------------------------------------
    def names(self):
        return list(self._infos)

    def entries(self):
        """[(nome, tamanho descomprimido, tamanho no zip, metodo)]"""
        return [(i.filename, i.file_size, i.compress_size, i.compress_type) for i in self._infos.values()]

    def read(self, name: str) -> bytes:
        if name in self._cache:
            return self._cache[name]
        info = self._infos.get(name)
        if info is None:
            raise P2sError(f"{self.path.name}: falta a entrada '{name}'. Entradas presentes: "
                           f"{', '.join(self._infos) or '(nenhuma)'}. O formato vale so para o PCSX2 "
                           f"{PCSX2_VERSION}.")
        if info.compress_type == COMPRESSION_ZSTD:
            data = self._read_zstd(info)
        else:
            try:
                data = self._zip.read(info)
            except (NotImplementedError, zipfile.BadZipFile, zlib.error) as error:
                raise P2sError(f"{self.path.name}: entrada '{name}' ilegivel ({error})") from None
        if len(data) != info.file_size:
            raise P2sError(f"{self.path.name}: entrada '{name}' com {len(data)} bytes, o zip diz {info.file_size}")
        expected = EXPECTED_SIZE.get(name)
        if expected is not None and len(data) != expected:
            raise P2sError(f"{self.path.name}: entrada '{name}' tem {len(data)} bytes, esperado {expected} "
                           f"(PCSX2 {PCSX2_VERSION}); formato de outra versao?")
        self._cache[name] = data
        return data

    def _read_zstd(self, info: zipfile.ZipInfo) -> bytes:
        try:
            import zstandard
        except ImportError:
            raise P2sError(f"{self.path.name}: a entrada '{info.filename}' usa Zstandard (metodo 93), que o "
                           f"`zipfile` da biblioteca padrao nao le, e o modulo `zstandard` nao esta instalado. "
                           f"Instale-o so na maquina de quem le savestates (`pip install zstandard`).") from None
        with self.path.open("rb") as handle:
            handle.seek(info.header_offset)
            header = handle.read(30)
            if len(header) < 30 or header[:4] != b"PK\x03\x04":
                raise P2sError(f"{self.path.name}: cabecalho local invalido para '{info.filename}'")
            name_len, extra_len = struct.unpack_from("<HH", header, 26)
            handle.seek(info.header_offset + 30 + name_len + extra_len)
            raw = handle.read(info.compress_size)
        if len(raw) != info.compress_size:
            raise P2sError(f"{self.path.name}: entrada '{info.filename}' truncada")
        try:
            return zstandard.ZstdDecompressor().decompress(raw, max_output_size=info.file_size)
        except zstandard.ZstdError as error:
            raise P2sError(f"{self.path.name}: Zstandard invalido em '{info.filename}': {error}") from None

    # --- entradas conhecidas ---------------------------------------------------------------
    def version_id(self) -> bytes:
        return self.read(ENTRY_VERSION)

    def vu1_micro(self) -> bytes:
        return self.read(ENTRY_VU1_MICRO)

    def vu1_data(self) -> bytes:
        return self.read(ENTRY_VU1_DATA)

    def ee_ram(self) -> bytes:
        return self.read(ENTRY_EE_RAM)

    def hwregs(self) -> bytes:
        return self.read(ENTRY_HWREGS)

    def _regs(self, base, table):
        hw = self.hwregs()
        return {name: struct.unpack_from("<I", hw, (base + off) & 0xFFFF)[0] for name, off in table.items()}

    def vif1_regs(self) -> dict:
        return self._regs(VIF1_BASE, VIF1_REGS)

    def dma1_regs(self) -> dict:
        return self._regs(DMA1_BASE, DMA1_REGS)

    def vu1_regs(self) -> dict:
        """Registradores do VU1 guardados em `PCSX2 Internal Structures.dat`.

        HIPOTESE de layout (verificada nos 10 savestates do projeto, PCSX2 2.9.131.0): depois da marca
        `vuMicroRegs`, o VU0 comeca em +0x30 e o VU1 em +0x652; cada um e VF[32] (16 bytes), VI[32]
        (16 bytes, so os 32 bits baixos importam) e ACC. VI16 = status, VI17 = MAC, VI18 = clip,
        VI20 = R, VI21 = I, VI22 = Q, VI23 = P. A checagem e o VF0 = (0,0,0,1.0) nos dois.
        """
        blob = self.read(ENTRY_INTERNAL)
        tag = blob.find(VU_REGS_TAG)
        if tag < 0:
            raise P2sError(f"{self.path.name}: a marca '{VU_REGS_TAG.decode()}' nao esta em "
                           f"'{ENTRY_INTERNAL}'; formato de outra versao do PCSX2?")
        base = tag + VU1_VF_FROM_TAG
        for name, start in (("VU0", tag + 0x30), ("VU1", base)):
            if blob[start:start + 16] != VF0:
                raise P2sError(f"{self.path.name}: VF0 do {name} nao confere em 0x{start:X}; o layout de "
                               f"'{ENTRY_INTERNAL}' vale so para o PCSX2 {PCSX2_VERSION}")
        vf = [struct.unpack_from("<4I", blob, base + 16 * i) for i in range(32)]
        vi = [struct.unpack_from("<I", blob, base + 0x200 + 16 * i)[0] for i in range(32)]
        acc = struct.unpack_from("<4I", blob, base + 0x400)
        return {"vf": vf, "vi": vi, "acc": acc}

    def dmac_regs(self) -> dict:
        hw = self.hwregs()
        return {n: struct.unpack_from("<I", hw, a & 0xFFFF)[0] for n, a in DMAC_REGS.items()}


def vu1_instructions(micro: bytes):
    """Lista de (lower, upper) da micromemoria do VU1: cada instrucao e [lower][upper], 8 bytes LE."""
    if len(micro) % 8:
        raise P2sError("micromemoria com tamanho que nao e multiplo de 8")
    return [struct.unpack_from("<II", micro, 8 * i) for i in range(len(micro) // 8)]


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = parser.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("list", help="lista as entradas")
    p.add_argument("savestate")
    p = sub.add_parser("vif1", help="mostra VIF1_*/DMA canal 1")
    p.add_argument("savestate")
    p = sub.add_parser("extract", help="extrai VU1 micro/dados, EE RAM e eeHwRegs para um diretorio")
    p.add_argument("savestate")
    p.add_argument("outdir")
    args = parser.parse_args(argv)
    try:
        state = Savestate(args.savestate)
        if args.cmd == "list":
            print(f"PCSX2 {PCSX2_VERSION} (versao fixada); id={state.version_id().hex()}")
            for name, size, packed, method in state.entries():
                print(f"{name}\t{size}\t{packed}\tmetodo={method}")
        elif args.cmd == "vif1":
            for table in (state.vif1_regs(), state.dma1_regs(), state.dmac_regs()):
                print(" ".join(f"{k}={v:08X}" for k, v in table.items()))
        else:
            out = Path(args.outdir)
            if _is_under(out, "local-data"):
                raise P2sError("recuso gravar dentro de local-data/ (somente leitura)")
            out.mkdir(parents=True, exist_ok=True)
            for name in (ENTRY_VU1_MICRO, ENTRY_VU1_DATA, ENTRY_EE_RAM, ENTRY_HWREGS):
                (out / name).write_bytes(state.read(name))
                print(f"{out / name}")
    except P2sError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
