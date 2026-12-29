"""Interpretador mínimo do EE para os testes do port: executa o código original lido do ELF local.

Só conhece as instruções que as funções testadas usam e recusa qualquer outra. Não faz parte do port.
"""
import math
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ELF = ROOT / "local-data" / "target" / "SLUS_213.04"
RAM_SIZE, SCRATCHPAD = 32 << 20, 0x70000000
STOP, STACK = 0xDEAD0000, 0x01FFF000
M32, M64, M128 = (1 << 32) - 1, (1 << 64) - 1, (1 << 128) - 1
# opcode -> (bytes, com sinal)
LOADS = {0x20: (1, True), 0x21: (2, True), 0x23: (4, True), 0x24: (1, False), 0x25: (2, False), 0x27: (4, False),
         0x37: (8, False), 0x1E: (16, False)}
STORES = {0x28: 1, 0x29: 2, 0x2B: 4, 0x3F: 8, 0x1F: 16}


def load_elf():
    """RAM do EE com os segmentos do executável."""
    data, ram = ELF.read_bytes(), bytearray(RAM_SIZE)
    offset, count = struct.unpack_from("<I", data, 28)[0], struct.unpack_from("<H", data, 44)[0]
    for i in range(count):
        kind, file_offset, address, _, file_size = struct.unpack_from("<5I", data, offset + 32 * i)
        if kind == 1 and address < RAM_SIZE:
            ram[address:address + file_size] = data[file_offset:file_offset + file_size]
    return ram


def signed(value, bits):
    value &= (1 << bits) - 1
    return value - (1 << bits) if value >> (bits - 1) else value


def halves(value):
    return struct.unpack("<8h", value.to_bytes(16, "little"))


def pack(values):
    return int.from_bytes(struct.pack("<8H", *(v & 0xFFFF for v in values)), "little")


def saturate(value):
    return max(-32768, min(32767, value))


def float_of(bits):
    """Valor de um registrador da FPU do EE: sem denormais (viram zero), infinito nem NaN (o expoente 255 é comum)."""
    if bits & 0x7F800000 == 0x7F800000:
        return math.ldexp(1 + (bits & 0x7FFFFF) / (1 << 23), 128) * (-1 if bits >> 31 else 1)
    return struct.unpack("<f", struct.pack("<I", bits))[0] if bits & 0x7F800000 else math.copysign(0.0, -(bits >> 31) or 1)


def sqrt_bits(a):
    """sqrt.s do EE: do módulo, cortada em direção ao zero."""
    bits = bits_of(math.sqrt(abs(a)))
    return bits - 1 if float_of(bits) ** 2 > abs(a) else bits  # o quadrado de um float é exato em double


def bits_of(value, error=0.0):
    """Float de 32 bits cortado em direção ao zero, como no EE. `error`: o que faltou em `value` (exato - value).

    Modelo, não medição: os bits de guarda do somador real não são imitados.
    """
    if error and value and (error > 0) != (value > 0):
        value = math.nextafter(value, 0.0)
    sign = 0x80000000 if math.copysign(1.0, value) < 0 else 0
    if value == 0 or abs(value) < 2.0 ** -126:
        return sign
    if abs(value) >= 2.0 ** 129:
        return sign | 0x7FFFFFFF
    mantissa, exponent = math.frexp(abs(value))
    return sign | exponent + 126 << 23 | int(mantissa * (1 << 24)) & 0x7FFFFF


def add_bits(a, b):
    value = a + b
    part = value - a
    return bits_of(value, (a - (value - part)) + (b - part))


def div_bits(a, b):
    if b == 0:
        return 0x7FFFFFFF | (0x80000000 if math.copysign(1.0, a) * math.copysign(1.0, b) < 0 else 0)
    bits = bits_of(a / b)
    return bits - 1 if abs(float_of(bits) * b) > abs(a) else bits  # o produto de dois floats é exato em double


class Wide(int):
    """O que um hook devolve quando o retorno tem 64 bits."""


class Machine:
    def __init__(self, ram):
        self.ram, self.pad = ram, bytearray(0x4000)
        self.vu0 = None  # criada no primeiro uso
        self.hooks = {}  # endereço -> função(a0, a1, a2, a3) que devolve v0 (None = 0)

    def word(self, address):
        return struct.unpack_from("<I", self.ram, address)[0]

    def set_word(self, address, value):
        struct.pack_into("<I", self.ram, address, value & M32)

    def where(self, address, size):
        memory, at = (self.pad, address - SCRATCHPAD) if address >= SCRATCHPAD else (self.ram, address)
        if size == 16:
            at &= ~15  # lq e sq ignoram os 4 bits baixos
        assert 0 <= at <= len(memory) - size and at % size == 0, f"acesso inválido: 0x{address:08X}"
        return memory, at

    def call(self, start, *args, gp=0, stack=STACK, floats=(), wide=False):
        """Chama a função e devolve v0 (32 bits, com sinal). `stack`: outra pilha, para chamar de dentro de um hook.
        `wide`: argumentos inteiros de 64 bits; o retorno de 64 bits fica em `self.v0`.
        `floats`: bits dos argumentos float ($f12 em diante); o retorno float fica em `self.f0`."""
        r, f, lo, hi, flag = [0] * 32, [0] * 32, 0, 0, False  # f: bits dos registradores da FPU
        r[4:4 + len(args)] = [signed(a, 64 if wide else 32) & M64 for a in args]
        r[28], r[29], r[31] = gp, stack, STOP
        f[12:12 + len(floats)] = floats
        pc, branch, sa = start, None, 0

        def low(i, value):  # escreve a metade baixa e mantém a alta
            r[i] = r[i] & ~M64 | value & M64

        while pc != STOP:
            if pc in self.hooks:
                self.registers, self.fregs = r, f  # a4 = r[8]; float: argumentos em f[12], retorno em f[0]
                value = self.hooks[pc](*(r[i] & M32 for i in range(4, 8))) or 0
                low(2, value if isinstance(value, Wide) else signed(value, 32))
                pc = r[31] & M32
                continue
            code = self.word(pc)
            op, rs, rt, rd = code >> 26, code >> 21 & 31, code >> 16 & 31, code >> 11 & 31
            amount, fn, imm = code >> 6 & 31, code & 63, signed(code, 16)
            a, b = r[rs], r[rt]
            after, branch = branch, None
            target = taken = None
            likely = False
            if code == 0 or code & 0xFFFFF83F == 0x0F:  # nop, sync
                pass
            elif op == 0:
                if fn in (0x04, 0x06, 0x07):  # sllv, srlv, srav
                    value = b << (a & 31) if fn == 4 else ((b & M32) if fn == 6 else signed(b, 32)) >> (a & 31)
                    low(rd, signed(value, 32))
                elif fn in (0x14, 0x16, 0x17):  # dsllv, dsrlv, dsrav
                    count = a & 63
                    low(rd, b << count if fn == 0x14 else (b & M64 if fn == 0x16 else signed(b, 64)) >> count)
                elif fn in (0x10, 0x12):  # mfhi, mflo
                    low(rd, hi if fn == 0x10 else lo)
                elif fn == 0x11:  # mthi, mtlo
                    hi = a
                elif fn == 0x13:
                    lo = a
                elif fn in (0x1A, 0x1B):  # div, divu
                    x, y = (signed(a, 32), signed(b, 32)) if fn == 0x1A else (a & M32, b & M32)
                    assert y, f"divisão por zero em 0x{pc:08X}"
                    quotient = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
                    lo, hi = signed(quotient, 32), signed(x - quotient * y, 32)
                elif fn == 0x26:
                    low(rd, a ^ b)
                elif fn in (0x38, 0x3C):  # dsll, dsll32
                    low(rd, b << amount + (32 if fn == 0x3C else 0))
                elif fn in (0x3B, 0x3F):  # dsra, dsra32
                    low(rd, signed(b, 64) >> amount + (32 if fn == 0x3F else 0))
                elif fn in (0x3A, 0x3E):  # dsrl, dsrl32
                    low(rd, (b & M64) >> amount + (32 if fn == 0x3E else 0))
                elif fn in (0x00, 0x02, 0x03):  # sll, srl, sra
                    value = (b << amount, (b & M32) >> amount, signed(b, 32) >> amount)[(0x00, 0x02, 0x03).index(fn)]
                    low(rd, signed(value, 32))
                elif fn in (0x08, 0x09):  # jr, jalr
                    target, taken = a & M32, True
                    if fn == 0x09:
                        low(rd, pc + 8)
                elif fn in (0x0A, 0x0B):  # movz, movn
                    if (b & M64 == 0) == (fn == 0x0A):
                        low(rd, a)
                elif fn == 0x18:  # mult, de 2 ou 3 operandos
                    product = signed(a, 32) * signed(b, 32)
                    lo, hi = signed(product, 32), signed(product >> 32, 32)
                    low(rd, lo)
                elif fn == 0x19:  # multu
                    product = (a & M32) * (b & M32)
                    lo, hi = signed(product, 32), signed(product >> 32, 32)
                    low(rd, lo)
                elif fn in (0x21, 0x23):  # addu, subu
                    low(rd, signed(a + b if fn == 0x21 else a - b, 32))
                elif fn == 0x24:
                    low(rd, a & b)
                elif fn == 0x25:
                    low(rd, a | b)
                elif fn == 0x27:
                    low(rd, ~(a | b))
                elif fn == 0x2A:
                    low(rd, signed(a, 64) < signed(b, 64))
                elif fn == 0x2B:
                    low(rd, a & M64 < b & M64)
                elif fn in (0x2D, 0x2F):  # daddu, dsubu
                    low(rd, a + b if fn == 0x2D else a - b)
                else:
                    self.unknown(pc, code)
            elif op == 1 and rt < 4:  # bltz, bgez, bltzl, bgezl
                taken, likely = (signed(a, 64) < 0) == (rt & 1 == 0), rt >= 2
            elif op == 1 and rt == 0x19:  # mtsah
                sa = ((a ^ code) & 7) * 2
            elif op in (2, 3):  # j, jal
                target, taken = pc & 0xF0000000 | (code & 0x3FFFFFF) << 2, True
                if op == 3:
                    low(31, pc + 8)
            elif op in (4, 5, 0x14, 0x15):  # beq, bne, beql, bnel
                taken, likely = ((a ^ b) & M64 == 0) == (op & 1 == 0), op >= 0x14
            elif op in (6, 7, 0x16, 0x17):  # blez, bgtz, blezl, bgtzl
                taken, likely = (signed(a, 64) <= 0) == (op & 1 == 0), op >= 0x16
            elif op in (0x08, 0x09):  # addi, addiu
                low(rt, signed(a + imm, 32))
            elif op == 0x0A:
                low(rt, signed(a, 64) < imm)
            elif op == 0x0B:
                low(rt, a & M64 < imm & M64)
            elif op == 0x0C:
                low(rt, a & code & 0xFFFF)
            elif op == 0x0D:
                low(rt, a | code & 0xFFFF)
            elif op == 0x0E:
                low(rt, a ^ code & 0xFFFF)
            elif op == 0x19:  # daddiu
                low(rt, a + imm)
            elif op in (0x1A, 0x1B, 0x2C, 0x2D):  # ldl, ldr, sdl, sdr
                address = a + imm & M32
                memory, at = self.where(address & ~7, 8)
                value, shift = int.from_bytes(memory[at:at + 8], "little"), (address & 7) * 8
                if op == 0x1A:
                    low(rt, b & (1 << 56 - shift) - 1 | value << 56 - shift)
                elif op == 0x1B:
                    low(rt, b & ~(M64 >> shift) | value >> shift)
                else:
                    b &= M64
                    value = (value & M64 << shift + 8 | b >> 56 - shift) if op == 0x2C else \
                        (value & (1 << shift) - 1 | b << shift)
                    memory[at:at + 8] = (value & M64).to_bytes(8, "little")
            elif op in (0x22, 0x26, 0x2A, 0x2E):  # lwl, lwr, swl, swr
                address = a + imm & M32
                memory, at = self.where(address & ~3, 4)
                value, shift, b = int.from_bytes(memory[at:at + 4], "little"), (address & 3) * 8, b & M32
                if op == 0x22:
                    low(rt, signed(b & (1 << 24 - shift) - 1 | value << 24 - shift, 32))
                elif op == 0x26:
                    low(rt, signed(b & ~(M32 >> shift) | value >> shift, 32))
                else:
                    value = (value & M32 << shift + 8 | b >> 24 - shift) if op == 0x2A else (value & (1 << shift) - 1 | b << shift)
                    memory[at:at + 4] = (value & M32).to_bytes(4, "little")
            elif op == 0x0F:
                low(rt, imm << 16)
            elif op in LOADS:
                size, sign = LOADS[op]
                memory, at = self.where((a + imm) & M32, size)
                value = int.from_bytes(memory[at:at + size], "little", signed=sign)
                if size == 16:
                    r[rt] = value
                else:
                    low(rt, value)
            elif op in STORES:
                size = STORES[op]
                memory, at = self.where((a + imm) & M32, size)
                memory[at:at + size] = (b & (1 << size * 8) - 1).to_bytes(size, "little")
            elif op in (0x31, 0x39):  # lwc1, swc1
                memory, at = self.where((a + imm) & M32, 4)
                if op == 0x31:
                    f[rt] = int.from_bytes(memory[at:at + 4], "little")
                else:
                    memory[at:at + 4] = f[rt].to_bytes(4, "little")
            elif op == 0x11 and rs == 0:  # mfc1
                low(rt, signed(f[rd], 32))
            elif op == 0x11 and rs == 4:  # mtc1
                f[rd] = b & M32
            elif op == 0x11 and rs == 8:  # bc1f, bc1t, bc1fl, bc1tl
                taken, likely = flag == (rt & 1 == 1), rt >= 2
            elif op == 0x11 and rs == 0x14 and fn == 0x20:  # cvt.s.w
                f[amount] = bits_of(float(signed(f[rd], 32)))
            elif op == 0x10 and rs == 0 and rd == 9:  # mfc0 $9: o contador do processador, parado aqui
                low(rt, 0)
            elif op == 0x11 and rs == 0x10:
                x, y = float_of(f[rd]), float_of(f[rt])
                if fn in (0, 1):  # add.s, sub.s
                    f[amount] = add_bits(x, y if fn == 0 else -y)
                elif fn == 2:
                    f[amount] = bits_of(x * y)
                elif fn == 3:
                    f[amount] = div_bits(x, y)
                elif fn == 4:  # no R5900 o operando do sqrt.s é o ft
                    f[amount] = sqrt_bits(y)
                elif fn in (5, 6, 7):  # abs.s, mov.s, neg.s
                    f[amount] = (f[rd] & 0x7FFFFFFF, f[rd], f[rd] ^ 0x80000000)[fn - 5]
                elif fn in (0x28, 0x29):  # max.s, min.s
                    f[amount] = f[rd] if (x >= y) == (fn == 0x28) or x == y else f[rt]
                elif fn == 0x24:  # cvt.w.s
                    f[amount] = max(-1 << 31, min((1 << 31) - 1, int(x))) & M32
                elif fn in (0x32, 0x34, 0x36):  # c.eq.s, c.lt.s, c.le.s
                    flag = (x == y, x < y, x <= y)[(0x32, 0x34, 0x36).index(fn)]
                else:
                    self.unknown(pc, code)
            elif op == 0x36:  # lqc2
                memory, at = self.where((a + imm) & M32, 16)
                self.cop2().vf[rt] = list(struct.unpack_from("<4I", memory, at))
            elif op == 0x12 and rs in (1, 5, 6):  # qmfc2, qmtc2, ctc2
                if rs == 1:
                    r[rt] = int.from_bytes(struct.pack("<4I", *self.cop2().vf[rd]), "little")
                elif rs == 5:
                    self.cop2().vf[rd] = list(struct.unpack("<4I", b.to_bytes(16, "little")))
                else:
                    assert 0 < rd < 16, "ctc2 só dos registradores inteiros"
                    self.cop2().vi[rd] = b & 0xFFFF
            elif op == 0x12 and rs >= 16 and fn == 0x38:  # vcallms
                self.cop2().start((code >> 6 & 0x7FFF) * 8)
            elif op == 0x1C and fn == 0:  # madd
                total = ((hi & M32) << 32 | lo & M32) + signed(a, 32) * signed(b, 32)
                lo, hi = signed(total, 32), signed(total >> 32, 32)
                low(rd, lo)
            elif op == 0x1C and fn == 0x18:  # mult1, com rd; o segundo par de lo e hi ninguém lê
                low(rd, signed(signed(a, 32) * signed(b, 32), 32))
            elif op == 0x1C and fn == 0x08 and amount in (0x16, 0x17):  # pextlh, ppach
                x, y = halves(a), halves(b)
                r[rd] = pack([v for pair in zip(y[:4], x[:4]) for v in pair] if amount == 0x16 else [*y[::2], *x[::2]])
            elif op == 0x1C and fn == 0x3F:  # psraw
                r[rd] = int.from_bytes(struct.pack("<4i", *(w >> amount for w in struct.unpack("<4i", b.to_bytes(16, "little")))),
                                       "little")
            elif op == 0x1C and fn == 0x09 and amount == 0x0E:  # pcpyld
                r[rd] = (a & M64) << 64 | b & M64
            elif op == 0x1C and fn == 0x29 and amount == 0x1B:  # pcpyh
                h = halves(b)
                r[rd] = pack([h[0]] * 4 + [h[4]] * 4)
            elif op == 0x1C and fn == 0x08 and amount in (0x14, 0x15):  # paddsh, psubsh
                sign = 1 if amount == 0x14 else -1
                r[rd] = pack(saturate(x + sign * y) for x, y in zip(halves(a), halves(b)))
            elif op == 0x1C and fn == 0x28 and amount == 0x1B:  # qfsrv
                r[rd] = ((a << 128 | b) >> sa * 8) & M128
            elif op == 0x1C and fn == 0x09 and amount == 0x12:  # pand
                r[rd] = a & b
            elif op == 0x1C and fn in (0x34, 0x37):  # psllh, psrah
                r[rd] = pack(h << (amount & 15) if fn == 0x34 else h >> (amount & 15) for h in halves(b))
            else:
                self.unknown(pc, code)
            r[0] = 0
            if taken:
                branch = target if target is not None else pc + 4 + imm * 4
            if likely and not taken:
                pc += 8  # o "likely" não tomado anula a instrução seguinte
            else:
                pc = after if after is not None else pc + 4
        self.f0, self.v0 = f[0], signed(r[2], 64)
        return signed(r[2], 32)

    def cop2(self):
        if self.vu0 is None:
            import vu0
            self.vu0 = vu0.Vu0(self.ram)
        return self.vu0

    @staticmethod
    def unknown(pc, code):
        raise AssertionError(f"instrução desconhecida em 0x{pc:08X}: {code:08X}")
