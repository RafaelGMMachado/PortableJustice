#!/usr/bin/env python3
"""Analise de pacotes GIF (tags + dados), sem dependencias.

Formato da tag GIF (documentacao publica, ps2tek): 128 bits; NLOOP = bits 0..14, EOP = bit 15,
PRE = bit 46, PRIM = bits 47..57, FLG = bits 58..59 (0 PACKED, 1 REGLIST, 2 IMAGE, 3 IMAGE
desativado), NREG = bits 60..63 (0 significa 16), REGS = 16 descritores de 4 bits nos 64 bits
altos. Dados: PACKED = NLOOP * NREG quadwords; REGLIST = NLOOP * NREG palavras de 64 bits
arredondadas para quadwords; IMAGE = NLOOP quadwords.
"""
from __future__ import annotations

import struct
from typing import NamedTuple

QW = 16
FLG_PACKED, FLG_REGLIST, FLG_IMAGE, FLG_DISABLED = range(4)


class Tag(NamedTuple):
    nloop: int
    eop: int
    pre: int
    prim: int
    flg: int
    nreg: int
    regs: tuple


def parse_tag(lo: int, hi: int) -> Tag:
    nreg = (lo >> 60) & 15 or 16
    return Tag(lo & 0x7FFF, (lo >> 15) & 1, (lo >> 46) & 1, (lo >> 47) & 0x7FF, (lo >> 58) & 3, nreg,
               tuple((hi >> (4 * i)) & 15 for i in range(nreg)))


def data_qwords(tag: Tag) -> int:
    if tag.flg == FLG_PACKED:
        return tag.nloop * tag.nreg
    if tag.flg == FLG_REGLIST:
        return (tag.nloop * tag.nreg + 1) // 2
    return tag.nloop


def split_packets(data: bytes, wrap_qwords=None, start=0, only_first=False, max_qwords=1 << 20):
    """Divide `data` em pacotes GIF (cada um termina em uma tag com EOP).

    Retorna (pacotes, resto): `pacotes` e uma lista de bytes; `resto` e o numero de quadwords
    finais que nao fecharam um pacote. Com `wrap_qwords` os enderecos dao a volta nesse limite
    (memoria do VU1: 1024). `start` e o quadword inicial. Com `only_first` para no primeiro EOP.
    """
    total = len(data) // QW
    modulo = wrap_qwords or total
    packets, position, taken, current, pending = [], start, 0, [], 0

    def qword(index):
        index %= modulo
        return data[QW * index:QW * index + QW]

    while taken < max_qwords and (wrap_qwords or position < total):
        tag = parse_tag(*struct.unpack("<QQ", qword(position)))
        count = 1 + data_qwords(tag)
        if not wrap_qwords and position + count > total:
            return packets, pending + total - position  # dados do ultimo pacote truncados
        current.append(b"".join(qword(position + i) for i in range(count)))
        position += count
        taken += count
        pending += count
        if tag.eop:
            packets.append(b"".join(current))
            current, pending = [], 0
            if only_first:
                break
    return packets, pending
