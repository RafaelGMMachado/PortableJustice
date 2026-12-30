"""Põe a RAM do console dentro de um executável de 32 bits, nos mesmos endereços.

O programa é ligado em 0x02100000, sem ASLR. Aqui a base dele passa para 0x000F0000 e entra na frente uma seção vazia que vai até lá:
o Windows reserva a faixa ao criar o processo, antes de pilhas, DLLs e heap. Nenhum outro endereço muda.
"""
import struct

BASE = 0x000F0000
LINKED = 0x02100000


def move(source, target):
    data = bytearray(open(source, "rb").read())
    long = lambda at: struct.unpack_from("<I", data, at)[0]
    half = lambda at: struct.unpack_from("<H", data, at)[0]
    put = lambda at, value: struct.pack_into("<I", data, at, value)
    pe = long(0x3C)
    count, optional = half(pe + 6), pe + 24
    assert data[pe:pe + 4] == b"PE\0\0" and half(optional) == 0x10B and long(optional + 28) == LINKED
    assert not half(optional + 70) & 0x40, "ASLR ligado"
    delta, table = LINKED - BASE, optional + half(pe + 20)
    sections = [[long(table + 40 * i + k) for k in (8, 12, 16, 20)] for i in range(count)]
    offset = lambda at: next(raw + at - start for size, start, stored, raw in sections if start <= at < start + max(size, stored))
    folders = [(long(optional + 96 + 8 * i), long(optional + 100 + 8 * i)) for i in range(long(optional + 92))]
    assert {i for i, (at, _) in enumerate(folders) if at} <= {1, 2, 5, 6, 9, 10, 12}, "diretório desconhecido"
    if folders[1][0]:  # importações
        at = offset(folders[1][0])
        while long(at + 12):
            for names in {long(at), long(at + 16)} - {0}:
                name = offset(names)
                while long(name):
                    if not long(name) >> 31:
                        put(name, long(name) + delta)
                    name += 4
            for k in (0, 12, 16):
                if long(at + k):
                    put(at + k, long(at + k) + delta)
            at += 20
    if folders[2][0]:  # recursos (o ícone): na árvore, só o lugar de cada um é endereço da imagem
        first = offset(folders[2][0])
        def walk(at):
            for entry in range(at + 16, at + 16 + 8 * (half(at + 12) + half(at + 14)), 8):
                below = long(entry + 4)
                if below >> 31:
                    walk(first + (below & 0x7FFFFFFF))
                else:
                    put(first + below, long(first + below) + delta)
        walk(first)
    if folders[6][0]:  # depuração
        first = offset(folders[6][0])
        for at in range(first, first + folders[6][1], 28):
            if long(at + 20):
                put(at + 20, long(at + 20) + delta)
    for i, (at, _) in enumerate(folders):
        if at:
            put(optional + 96 + 8 * i, at + delta)
    put(optional + 96 + 8 * 5, 0), put(optional + 100 + 8 * 5, 0)  # sem relocação
    for k in (16, 20, 24, 56):
        put(optional + k, long(optional + k) + delta)
    put(optional + 28, BASE)
    for i in range(count):
        put(table + 40 * i + 12, long(table + 40 * i + 12) + delta)
    end = table + 40 * count
    assert end + 40 <= long(optional + 60) and not any(data[end:end + 40]), "sem lugar para mais uma seção"
    data[table + 40:end + 40] = data[table:end]
    data[table:table + 40] = struct.pack("<8s6I2HI", b".ram", sections[0][1] + delta - 0x1000, 0x1000, 0, 0, 0, 0, 0, 0, 0xE0000080)
    struct.pack_into("<H", data, pe + 6, count + 1)
    struct.pack_into("<H", data, pe + 22, half(pe + 22) | 1)
    put(optional + 88, 0)
    open(target, "wb").write(data)
