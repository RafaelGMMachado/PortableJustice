#!/usr/bin/env python3
"""Decodificador do conjunto de instrucoes do VU1 (R5900 Emotion Engine), sem dependencias.

Regras usadas: a codificacao publica das instrucoes do VU (VU User's Manual, "Upper/Lower
Instruction Set"; ps2tek). Nada foi copiado de outros projetos: as tabelas abaixo foram
escritas a partir da descricao dos campos.

Uma instrucao de microcodigo tem 64 bits: palavra baixa (lower) e palavra alta (upper); na
memoria o lower vem primeiro. Bits da palavra alta: 31 = I (o lower e uma constante float),
30 = E (fim do microprograma), 29 = M, 28 = D, 27 = T, 24..21 = dest (x,y,z,w), 20..16 = ft,
15..11 = fs, 10..6 = fd, 5..0 = opcode. Um mnemonico fica como texto sem ponto (ex. "ADDx").
"""
from __future__ import annotations

from typing import NamedTuple

UPPER_I = 0x80000000
UPPER_E = 0x40000000
UPPER_M = 0x20000000
UPPER_D = 0x10000000
UPPER_T = 0x08000000

_BC = "xyzw"

# Opcodes superiores 0x00..0x2F (bits 5:0).
_UPPER_BC_FAMILIES = ["ADD", "SUB", "MADD", "MSUB", "MAX", "MINI", "MUL"]  # 0x00..0x1B, 4 cada
_UPPER_0x1C = {0x1C: "MULq", 0x1D: "MAXi", 0x1E: "MULi", 0x1F: "MINIi",
               0x20: "ADDq", 0x21: "MADDq", 0x22: "ADDi", 0x23: "MADDi",
               0x24: "SUBq", 0x25: "MSUBq", 0x26: "SUBi", 0x27: "MSUBi",
               0x28: "ADD", 0x29: "MADD", 0x2A: "MUL", 0x2B: "MAX",
               0x2C: "SUB", 0x2D: "MSUB", 0x2E: "OPMSUB", 0x2F: "MINI"}

# Opcodes 0x3C..0x3F: o indice vem dos bits 10:6; a coluna, dos bits 1:0.
_UPPER_SPECIAL = {
    0x0: ["ADDAx", "ADDAy", "ADDAz", "ADDAw"],
    0x1: ["SUBAx", "SUBAy", "SUBAz", "SUBAw"],
    0x2: ["MADDAx", "MADDAy", "MADDAz", "MADDAw"],
    0x3: ["MSUBAx", "MSUBAy", "MSUBAz", "MSUBAw"],
    0x4: ["ITOF0", "ITOF4", "ITOF12", "ITOF15"],
    0x5: ["FTOI0", "FTOI4", "FTOI12", "FTOI15"],
    0x6: ["MULAx", "MULAy", "MULAz", "MULAw"],
    0x7: ["MULAq", "ABS", "MULAi", "CLIP"],
    0x8: ["ADDAq", "MADDAq", "ADDAi", "MADDAi"],
    0x9: ["SUBAq", "MSUBAq", "SUBAi", "MSUBAi"],
    0xA: ["ADDA", "MADDA", "MULA", None],
    0xB: ["SUBA", "MSUBA", "OPMULA", "NOP"],
}

# Lower, 7 bits altos (31:25).
_LOWER_MAIN = {0x00: "LQ", 0x01: "SQ", 0x04: "ILW", 0x05: "ISW", 0x08: "IADDIU", 0x09: "ISUBIU",
               0x10: "FCEQ", 0x11: "FCSET", 0x12: "FCAND", 0x13: "FCOR",
               0x14: "FSEQ", 0x15: "FSSET", 0x16: "FSAND", 0x17: "FSOR",
               0x18: "FMEQ", 0x1A: "FMAND", 0x1B: "FMOR", 0x1C: "FCGET",
               0x20: "B", 0x21: "BAL", 0x24: "JR", 0x25: "JALR",
               0x28: "IBEQ", 0x29: "IBNE", 0x2C: "IBLTZ", 0x2D: "IBGTZ", 0x2E: "IBLEZ", 0x2F: "IBGEZ"}
_LOWER_ALU = {0x30: "IADD", 0x31: "ISUB", 0x32: "IADDI", 0x34: "IAND", 0x35: "IOR"}
# Lower especial (op6 = 0x3C..0x3F): chave (bits 10:6, bits 1:0).
_LOWER_SPECIAL = {
    (0x0C, 0): "MOVE", (0x0C, 1): "MR32",  # MOVE sem componentes (0x8000033C) e o NOP do montador
    (0x0D, 0): "LQI", (0x0D, 1): "SQI", (0x0D, 2): "LQD", (0x0D, 3): "SQD",
    (0x0E, 0): "DIV", (0x0E, 1): "SQRT", (0x0E, 2): "RSQRT", (0x0E, 3): "WAITQ",
    (0x0F, 0): "MTIR", (0x0F, 1): "MFIR", (0x0F, 2): "ILWR", (0x0F, 3): "ISWR",
    (0x10, 0): "RNEXT", (0x10, 1): "RGET", (0x10, 2): "RINIT", (0x10, 3): "RXOR",
    (0x19, 0): "MFP", (0x1A, 0): "XTOP", (0x1A, 1): "XITOP", (0x1B, 0): "XGKICK",
    (0x1C, 0): "ESADD", (0x1C, 1): "ERSADD", (0x1C, 2): "ELENG", (0x1C, 3): "ERLENG",
    (0x1D, 0): "EATANxy", (0x1D, 1): "EATANxz", (0x1D, 2): "ESUM",
    (0x1E, 0): "ESQRT", (0x1E, 1): "ERSQRT", (0x1E, 2): "ERCPR", (0x1E, 3): "WAITP",
    (0x1F, 0): "ESIN", (0x1F, 1): "EATAN", (0x1F, 2): "EEXP",
}


class Upper(NamedTuple):
    name: str          # "ADDx", "MADDq", "NOP", "?" se desconhecido
    dest: int          # mascara 4 bits: bit3 = x, bit0 = w
    ft: int
    fs: int
    fd: int
    bc: int            # 0..3 (x,y,z,w) quando o mnemonico tem broadcast; senao -1
    e: bool
    m: bool
    d: bool
    t: bool


class Lower(NamedTuple):
    name: str
    dest: int
    ft: int            # tambem "it" nas instrucoes inteiras
    fs: int            # tambem "is"
    fd: int            # tambem "id" e imm5 (IADDI)
    imm: int           # imediato ja com sinal/zero-extend conforme a instrucao
    fsf: int           # campo fsf (bits 22:21) das instrucoes DIV/SQRT/RSQRT/E*
    ftf: int           # campo ftf (bits 24:23)


def decode_upper(word: int) -> Upper:
    op6 = word & 0x3F
    dest, ft, fs, fd = (word >> 21) & 15, (word >> 16) & 31, (word >> 11) & 31, (word >> 6) & 31
    bc = -1
    if op6 < 0x1C:
        name = _UPPER_BC_FAMILIES[op6 >> 2] + _BC[op6 & 3]
        bc = op6 & 3
    elif op6 < 0x30:
        name = _UPPER_0x1C[op6]
    else:
        name = None
        if op6 >= 0x3C:
            row = _UPPER_SPECIAL.get(fd)
            name = row[op6 & 3] if row else None
            if name and name[-1] in _BC and name.startswith(("ADDA", "SUBA", "MADDA", "MSUBA", "MULA")) \
                    and name not in ("ADDA", "SUBA", "MADDA", "MSUBA", "MULA"):
                bc = _BC.index(name[-1])
    if name is None:
        name = "?"
    return Upper(name, dest, ft, fs, fd, bc, bool(word & UPPER_E), bool(word & UPPER_M),
                 bool(word & UPPER_D), bool(word & UPPER_T))


def _sext(value: int, bits: int) -> int:
    return value - (1 << bits) if value & (1 << (bits - 1)) else value


def decode_lower(word: int) -> Lower:
    op7 = word >> 25
    dest, ft, fs, fd = (word >> 21) & 15, (word >> 16) & 31, (word >> 11) & 31, (word >> 6) & 31
    fsf, ftf = (word >> 21) & 3, (word >> 23) & 3
    imm = 0
    if op7 == 0x40:
        op6 = word & 0x3F
        if op6 in _LOWER_ALU:
            name = _LOWER_ALU[op6]
            imm = _sext(fd, 5) if name == "IADDI" else 0
        elif op6 >= 0x3C:
            name = _LOWER_SPECIAL.get(((word >> 6) & 31, op6 & 3), "?")
            if name == "MOVE" and dest == 0:
                name = "NOP"
        else:
            name = "?"
    else:
        name = _LOWER_MAIN.get(op7, "?")
        if name in ("LQ", "SQ", "ILW", "ISW"):
            imm = _sext(word & 0x7FF, 11)
        elif name in ("IADDIU", "ISUBIU"):
            imm = ((word >> 10) & 0x7800) | (word & 0x7FF)
        elif name in ("FCEQ", "FCSET", "FCAND", "FCOR"):
            imm = word & 0xFFFFFF
        elif name in ("FSEQ", "FSSET", "FSAND", "FSOR"):
            imm = ((word >> 10) & 0x800) | (word & 0x7FF)
        elif name in ("B", "BAL", "IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ"):
            imm = _sext(word & 0x7FF, 11)
    return Lower(name, dest, ft, fs, fd, imm, fsf, ftf)


def dest_text(dest: int) -> str:
    return "".join(c for c, bit in zip("xyzw", (8, 4, 2, 1)) if dest & bit)


def disassemble(lower: int, upper: int) -> str:
    """Texto curto do par (so mnemonicos e registradores, para relatorios e testes)."""
    u = decode_upper(upper)
    uname = u.name
    utext = f"{uname}.{dest_text(u.dest)} vf{u.fd}, vf{u.fs}, vf{u.ft}" if uname != "NOP" else "NOP"
    if upper & UPPER_I:
        ltext = f"I={lower:08X}"
    else:
        low = decode_lower(lower)
        ltext = f"{low.name} dest={dest_text(low.dest)} t={low.ft} s={low.fs} d={low.fd} imm={low.imm}"
    flags = "".join(c for c, bit in (("E", UPPER_E), ("M", UPPER_M), ("D", UPPER_D), ("T", UPPER_T)) if upper & bit)
    return f"{utext} | {ltext}" + (f" [{flags}]" if flags else "")
