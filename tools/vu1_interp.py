#!/usr/bin/env python3
"""Interpretador do VU1 (Emotion Engine) em Python, para as instrucoes do bloco B.

Regras usadas (documentacao publica do VU: VU User's Manual e ps2tek; nada de outros projetos
foi copiado; o que nao foi confirmado e HIPOTESE e esta marcado):

* Par superior/inferior executado por ciclo. O VF muda 4 ciclos depois da emissao, venha do superior
  ou do inferior; o VI e o ACC, no ciclo seguinte (MULA e MADD seguidos nao esperam). A leitura de um
  campo de VF com escrita pendente trava o par (interlock) ate a escrita, campo a campo; por isso o
  resultado e sempre o sequencial, mas a conta de ciclos e flags depende da latencia, e o microcodigo
  do jogo le flags num ciclo exato. Se os dois lados do par escrevem o mesmo VF, vale o superior. Os dois halves de um par leem o estado
  do inicio do ciclo (um nao ve a escrita do outro).
* Flags MAC/status/clip: escritos 4 ciclos depois da emissao; as instrucoes que os leem NAO
  travam (veem o valor ja confirmado). Contamos em `hazards` quando uma leitura pegou uma escrita
  de flag ainda pendente (se o microcodigo faz isso, a latencia importa).
* DIV/SQRT/RSQRT: Q muda 7/7/13 ciclos depois; a leitura de Q antes disso ve o valor antigo
  (contado em `hazards`); WAITQ trava ate Q; uma nova DIV trava ate a unidade ficar livre.
* Aritmetica de ponto flutuante do VU: sem Inf/NaN (expoente 255 e normal), denormais viram
  zero, resultado truncado para zero (HIPOTESE: arredondamento "chop"), estouro vira +-0x7FFFFFFF
  (flag O), underflow vira +-0 (flags U e Z). MADD/MSUB: o produto e truncado a float antes de
  somar (HIPOTESE). DIV por zero: Q = +-0x7F7FFFFF, flag D (ou I se 0/0).
* MAC: 16 bits, nibble O (0..3), U (4..7), S (8..11), Z (12..15), x = bit 3 de cada nibble
  (HIPOTESE de layout; ps2tek). Status: Z,S,U,O em 0..3, I em 4, D em 5, pegajosos em 6..11.
  MAX/MINI/ABS/ITOF/FTOI nao atualizam MAC/status (HIPOTESE).
* XGKICK le o pacote da memoria do VU1 no momento da emissao e o segue ate o EOP (a transferencia
  real e assincrona; HIPOTESE de que o microcodigo nao reescreve o buffer antes do fim).
* Desvios: alvo = pc + 1 + imm; o slot de atraso executa antes do salto; desvio dentro de slot de
  atraso nao e suportado (erro). JR/JALR/BAL usam o numero da instrucao (endereco / 8).

O que nao esta implementado levanta `Unsupported` com o nome da instrucao (E-unit, R-register,
EATAN etc.): o relatorio lista essas instrucoes.
"""
from __future__ import annotations

import struct
from typing import NamedTuple

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gif_stream as gs  # noqa: E402
import vu_isa as isa  # noqa: E402

_FMAC_NAME = re.compile(r"(MADD|MSUB|MUL|ADD|SUB|MAX|MINI)(A?)([xyzwiq]?)")

MICRO_INSTRUCTIONS = 2048
DATA_QWORDS = 1024
FMAC_LATENCY = 4
LOAD_LATENCY = 4
LOWER_LATENCY = 1
DIV_LATENCY = {"DIV": 7, "SQRT": 7, "RSQRT": 13}
MAX_FLOAT_FMAC = 0x7FFFFFFF
MAX_FLOAT_DIV = 0x7F7FFFFF
VF_ONE = 0x3F800000

STATUS_Z, STATUS_S, STATUS_U, STATUS_O, STATUS_I, STATUS_D = 1, 2, 4, 8, 0x10, 0x20


class Unsupported(Exception):
    """Instrucao ainda nao implementada ou comportamento fora do que o interpretador cobre."""


class StepLimit(Exception):
    pass


# --------------------------------------------------------------------------------------------
# Aritmetica de float do VU, exata em inteiros: valor = (-1)^s * m * 2^e
# --------------------------------------------------------------------------------------------
def unpack(bits: int):
    exponent = (bits >> 23) & 255
    if exponent == 0:  # denormal ou zero: zero
        return bits >> 31, 0, 0
    return bits >> 31, (bits & 0x7FFFFF) | 0x800000, exponent - 150


class Options:
    """Variantes de arredondamento medidas contra o PCSX2 (ver docs/port/GRAPHICS_RESEARCH.md)."""
    round_nearest = False   # False: trunca para zero (modo "chop")
    fused_madd = False      # True: MADD/MSUB somam o produto exato e arredondam uma vez
    interlock = True        # False: a leitura de VF/ACC com escrita pendente ve o valor antigo


def pack(sign: int, mantissa: int, exponent: int):
    """Arredonda a 24 bits (Options.round_nearest). Retorna (bits, estouro, underflow)."""
    if mantissa == 0:
        return sign << 31, False, False
    length = mantissa.bit_length()
    if length > 24:
        shift = length - 24
        remainder = mantissa & ((1 << shift) - 1)
        mantissa >>= shift
        exponent += shift
        if Options.round_nearest:
            half = 1 << (shift - 1)
            if remainder > half or (remainder == half and mantissa & 1):
                mantissa += 1
                if mantissa == 1 << 24:
                    mantissa >>= 1
                    exponent += 1
    else:
        mantissa <<= 24 - length
        exponent -= 24 - length
    biased = exponent + 150
    if biased <= 0:
        return sign << 31, False, True
    if biased > 255:
        return (sign << 31) | MAX_FLOAT_FMAC, True, False
    return (sign << 31) | (biased << 23) | (mantissa & 0x7FFFFF), False, False


def f_add(a: int, b: int):
    sa, ma, ea = unpack(a)
    sb, mb, eb = unpack(b)
    if ma == 0 and mb == 0:
        return (sa & sb) << 31, False, False
    if ma == 0:
        return pack(sb, mb, eb)
    if mb == 0:
        return pack(sa, ma, ea)
    e = min(ea, eb)
    total = (-ma if sa else ma) * (1 << (ea - e)) + (-mb if sb else mb) * (1 << (eb - e))
    if total == 0:
        return 0, False, False
    return pack(1 if total < 0 else 0, abs(total), e)


def f_sub(a: int, b: int):
    return f_add(a, b ^ 0x80000000)


def f_fma(acc: int, a: int, b: int, subtract: bool):
    """acc +- a*b com o produto exato e um unico arredondamento (Options.fused_madd)."""
    sc, mc, ec = unpack(acc)
    sa, ma, ea = unpack(a)
    sb, mb, eb = unpack(b)
    sp, mp, ep = sa ^ sb ^ (1 if subtract else 0), ma * mb, ea + eb
    if mp == 0:
        return f_add(acc, 0)
    if mc == 0:
        return pack(sp, mp, ep)
    e = min(ec, ep)
    total = (-mc if sc else mc) * (1 << (ec - e)) + (-mp if sp else mp) * (1 << (ep - e))
    if total == 0:
        return 0, False, False
    return pack(1 if total < 0 else 0, abs(total), e)


def f_mul(a: int, b: int):
    sa, ma, ea = unpack(a)
    sb, mb, eb = unpack(b)
    return pack(sa ^ sb, ma * mb, ea + eb) if ma and mb else ((sa ^ sb) << 31, False, False)


def f_div(a: int, b: int):
    """Retorna (bits, status). a / b com truncamento; status = bits I/D."""
    sa, ma, ea = unpack(a)
    sb, mb, eb = unpack(b)
    sign = sa ^ sb
    if mb == 0:
        return (sign << 31) | MAX_FLOAT_DIV, (STATUS_I if ma == 0 else STATUS_D)
    if ma == 0:
        return sign << 31, 0
    shift = 30
    bits, over, _under = pack(sign, (ma << shift) // mb, ea - eb - shift)
    return (bits & 0x80000000) | MAX_FLOAT_DIV if over else bits, 0


def f_sqrt(b: int):
    """sqrt(|b|); status I se b negativo."""
    sb, mb, eb = unpack(b)
    status = STATUS_I if sb and mb else 0
    if mb == 0:
        return 0, status
    if eb & 1:
        mb <<= 1
        eb -= 1
    root = _isqrt(mb << 48)
    return pack(0, root, (eb - 48) // 2)[0], status


def f_rsqrt(a: int, b: int):
    """a / sqrt(|b|); status I se b negativo, D se b zero e a nao zero, I se ambos zero."""
    sa, ma, ea = unpack(a)
    sb, mb, eb = unpack(b)
    if mb == 0:
        return (sa << 31) | MAX_FLOAT_DIV, (STATUS_I if ma == 0 else STATUS_D)
    status = STATUS_I if sb else 0
    if ma == 0:
        return sa << 31, status
    if eb & 1:
        mb <<= 1
        eb -= 1
    root = _isqrt(mb << 48)  # sqrt(mb * 2^48) = sqrt(mb) * 2^24, exp = (eb - 48) / 2
    bits, over, _under = pack(sa, (ma << 54) // root, ea - (eb - 48) // 2 - 54)
    return ((bits & 0x80000000) | MAX_FLOAT_DIV if over else bits), status


def _isqrt(n: int) -> int:
    from math import isqrt
    return isqrt(n)


def f_itof(value: int, shift: int):
    """int32 -> float / 2^shift (exato antes do truncamento)."""
    signed = value - (1 << 32) if value & 0x80000000 else value
    if signed == 0:
        return 0
    return pack(1 if signed < 0 else 0, abs(signed), -shift)[0]


def f_ftoi(bits: int, shift: int):
    """float * 2^shift -> int32 truncado, saturado."""
    sign, mantissa, exponent = unpack(bits)
    if mantissa == 0:
        return 0
    exponent += shift
    value = mantissa << exponent if exponent >= 0 else mantissa >> -exponent
    if sign:
        return 0x80000000 if value >= 0x80000000 else (-value) & 0xFFFFFFFF
    return 0x7FFFFFFF if value > 0x7FFFFFFF else value


def f_key(bits: int):
    """Chave de ordenacao do float do VU (denormal = zero, -0 == +0)."""
    sign, mantissa, _ = unpack(bits)
    magnitude = bits & 0x7FFFFFFF if mantissa else 0
    return -magnitude if sign else magnitude


def flush(bits: int):
    return bits if (bits >> 23) & 255 else bits & 0x80000000


# --------------------------------------------------------------------------------------------
class Xgkick(NamedTuple):
    pc: int
    cycle: int
    address: int       # quadword no VU1
    data: bytes        # bytes do pacote GIF seguido ate o EOP (vazio se nao fechou)
    closed: bool       # True se achou um EOP
    written: bytes     # 1 por palavra de 32 bits do pacote que o microcodigo ja escreveu nesta execucao


class RunResult(NamedTuple):
    xgkicks: list
    cycles: int
    steps: int
    hazards: dict
    pcs: list          # pcs executados (pares)
    finished: bool     # saiu pelo bit E
    error: str         # "" ou a mensagem de erro (Unsupported / limite)


def isa_target(up: isa.Upper):
    """O VF que o superior escreve; 0 se nenhum."""
    if up.name in ("NOP", "?", "CLIP", "OPMULA") or re.fullmatch(r"(MADD|MSUB|MUL|ADD|SUB)A[xyzwiq]?", up.name):
        return 0
    return up.ft if up.name == "ABS" or up.name.startswith(("ITOF", "FTOI")) else up.fd


class VU1:
    def __init__(self, micro, data: bytes, vf=None, vi=None, acc=None, top=0, itop=0):
        if len(micro) != MICRO_INSTRUCTIONS:
            raise ValueError(f"micromemoria com {len(micro)} instrucoes, esperado {MICRO_INSTRUCTIONS}")
        if len(data) != DATA_QWORDS * 16:
            raise ValueError(f"memoria de dados com {len(data)} bytes, esperado {DATA_QWORDS * 16}")
        self.micro = micro
        self.mem = bytearray(data)
        self.vf = [list(row) for row in vf] if vf else [[0, 0, 0, 0] for _ in range(32)]
        self.vf[0] = [0, 0, 0, VF_ONE]
        self.acc = list(acc) if acc else [0, 0, 0, 0]
        regs = list(vi) if vi else [0] * 32
        self.vi = [x & 0xFFFF for x in regs[:16]]
        self.vi[0] = 0
        self.status = regs[16] & 0xFFF if len(regs) > 16 else 0
        self.mac = regs[17] & 0xFFFF if len(regs) > 17 else 0
        self.clip = regs[18] & 0xFFFFFF if len(regs) > 18 else 0
        self.r = regs[20] if len(regs) > 20 else 0
        self.i = regs[21] if len(regs) > 21 else 0
        self.q = regs[22] if len(regs) > 22 else 0
        self.top, self.itop = top & 0x3FF, itop & 0x3FF
        self.cycle = 0
        self.pending = []          # (due, seq, kind, ...)
        self._seq = 0
        self._vf_due = {}          # reg -> due mais tarde
        self._acc_due = 0
        self._flag_due = 0
        self._q_due = 0
        self._decoded = {}
        self.hazards = {"stall_ciclos": 0, "leitura_vf_pendente": 0, "leitura_flag_pendente": 0, "leitura_q_pendente": 0,
                        "vi_escrito_pelo_anterior_lido_por_desvio": 0}
        self.xgkicks = []
        self.written = set()       # indices de palavras de 32 bits escritas por SQ/SQI/SQD/ISW/ISWR
        self.writers = {}          # palavra -> pc da ultima escrita (diagnostico)
        self._pc = 0
        self._lower_values = {}    # VF que o inferior do par le (ver _issue_lower)
        self._last_vi_write = (-1, -1)  # (ciclo, registrador) do ultimo VI escrito por instrucao inteira

    # --- fila de escritas ----------------------------------------------------------------
    def _enqueue(self, latency, kind, *args):
        self._seq += 1
        due = self.cycle + latency
        self.pending.append((due, self._seq, kind) + args)
        return due

    def _commit(self):
        if not self.pending:
            return
        ready = sorted(p for p in self.pending if p[0] <= self.cycle)
        if not ready:
            return
        self.pending = [p for p in self.pending if p[0] > self.cycle]
        for due, _seq, kind, *args in ready:
            if kind == "vf":
                reg, values = args
                if reg:
                    for comp, bits in values:
                        self.vf[reg][comp] = bits
            elif kind == "acc":
                for comp, bits in args[0]:
                    self.acc[comp] = bits
            elif kind == "vi":
                if args[0]:
                    self.vi[args[0]] = args[1] & 0xFFFF
            elif kind == "flags":
                mac, low = args
                self.mac = mac
                self.status = (self.status & ~0xF) | low | (low << 6)
            elif kind == "clip":
                self.clip = ((self.clip << 6) | args[0]) & 0xFFFFFF
            elif kind == "q":
                self.q = args[0]
                self.status = ((self.status & ~0x30) | args[1]) | ((args[1] >> 4) << 10)
            else:
                raise AssertionError(kind)
        # recalcula os "due" por registrador a partir do que sobrou
        self._vf_due = {}
        self._acc_due = self._flag_due = self._q_due = 0
        for due, _s, kind, *args in self.pending:
            if kind == "vf":
                self._track_vf(args[0], args[1], due)
            elif kind == "acc":
                self._acc_due = max(self._acc_due, due)
            elif kind in ("flags", "clip"):
                self._flag_due = max(self._flag_due, due)
            elif kind == "q":
                self._q_due = max(self._q_due, due)

    def _track_vf(self, reg, values, due):
        if reg:
            for comp, _bits in values:
                self._vf_due[reg, comp] = max(self._vf_due.get((reg, comp), 0), due)

    def _advance_to(self, cycle):
        if cycle > self.cycle:
            self.hazards["stall_ciclos"] += cycle - self.cycle
            self.cycle = cycle
        self._commit()

    def _enqueue_tracked(self, latency, kind, *args):
        due = self._enqueue(latency, kind, *args)
        if kind == "vf":
            self._track_vf(args[0], args[1], due)
        elif kind == "acc":
            self._acc_due = max(self._acc_due, due)
        elif kind in ("flags", "clip"):
            self._flag_due = max(self._flag_due, due)
        elif kind == "q":
            self._q_due = max(self._q_due, due)

    # --- leitura de registradores (com interlock) -----------------------------------------
    def read_vf(self, reg, dest=15):
        due = max(self._vf_due.get((reg, comp), 0) for comp in range(4) if dest & (8 >> comp)) if dest else 0
        if due > self.cycle:
            if not Options.interlock:
                self.hazards["leitura_vf_pendente"] += 1
                return self.vf[reg]
            self._advance_to(due)
        return self.vf[reg]

    def read_acc(self):
        if self._acc_due > self.cycle:
            if not Options.interlock:
                self.hazards["leitura_vf_pendente"] += 1
                return self.acc
            self._advance_to(self._acc_due)
        return self.acc

    def read_flags(self):
        if self._flag_due > self.cycle:
            self.hazards["leitura_flag_pendente"] += 1
        return self.mac, self.status, self.clip

    def read_q(self):
        if self._q_due > self.cycle:
            self.hazards["leitura_q_pendente"] += 1
        return self.q

    # --- memoria -----------------------------------------------------------------------------
    def _qw_addr(self, value):
        return (value & 0x3FF) * 16

    def load_qw(self, index):
        return struct.unpack_from("<4I", self.mem, self._qw_addr(index))

    def store_comp(self, index, comp, bits):
        offset = self._qw_addr(index) + 4 * comp
        self.written.add(offset >> 2)
        self.writers[offset >> 2] = self._pc
        struct.pack_into("<I", self.mem, offset, bits & 0xFFFFFFFF)

    # --- execucao ------------------------------------------------------------------------------
    def decode(self, pc):
        cached = self._decoded.get(pc)
        if cached is None:
            lower, upper = self.micro[pc]
            cached = (lower, upper, isa.decode_upper(upper),
                      None if upper & isa.UPPER_I else isa.decode_lower(lower))
            self._decoded[pc] = cached
        return cached

    def run(self, entry_pc: int, max_steps: int = 200000) -> RunResult:
        """Executa a partir de `entry_pc` (indice da instrucao, como o operando do MSCAL / 8)
        ate o par com bit E (mais o slot de atraso). Erros viram `RunResult.error`."""
        pc, steps, pcs = entry_pc & 0x7FF, 0, []
        jump = None          # alvo do desvio pendente (o proximo par e o slot de atraso)
        end_next = False     # o par anterior tinha o bit E (o proximo e o ultimo)
        finished, error = False, ""
        try:
            while True:
                if steps >= max_steps:
                    raise StepLimit(f"limite de {max_steps} pares sem E")
                steps += 1
                self._commit()
                pcs.append(pc)
                in_slot = jump is not None or end_next
                taken = self.step(pc)
                has_e = bool(self.micro[pc][1] & isa.UPPER_E)
                if in_slot and (taken is not None or has_e):
                    raise Unsupported(f"desvio ou bit E dentro de slot de atraso (pc {pc})")
                if taken is not None and has_e:
                    raise Unsupported(f"desvio no mesmo par do bit E (pc {pc})")
                self.cycle += 1
                if in_slot:
                    if end_next:
                        finished = True
                        break
                    pc, jump = jump, None
                    continue
                if taken is not None:
                    jump = taken & 0x7FF
                elif has_e:
                    end_next = True
                pc = (pc + 1) & 0x7FF
        except (Unsupported, StepLimit) as exc:
            error = f"{type(exc).__name__}: {exc}"
        if finished:  # esvazia o pipeline
            self._advance_to(max([self.cycle] + [p[0] for p in self.pending]))
        return RunResult(self.xgkicks, self.cycle, steps, dict(self.hazards), pcs, finished, error)

    # Executa um par; devolve o alvo do desvio (instrucoes) ou None.
    def step(self, pc):
        lower_word, _upper_word, up, low = self.decode(pc)
        self._pc = pc
        self._lower_values = {} if low is None else self._issue_lower(low)
        self._exec_upper(up, pc)
        if low is not None:
            return self._exec_lower(low, lower_word, pc)
        self.i = lower_word  # bit I: a constante do par, que so vale a partir do par seguinte
        return None

    def _issue_lower(self, low):
        """As duas metades do par saem juntas: o que o inferior espera (VF pendente, unidade de divisao, WAITQ) trava
        tambem o superior, e o inferior le os VF de antes do par. Devolve esses valores por registrador."""
        name, regs = low.name, ()
        if name in ("SQ", "SQI", "SQD", "MOVE"):
            regs = ((low.fs, low.dest),)
        elif name == "MR32":
            regs = ((low.fs, (low.dest >> 1) | (low.dest & 1) << 3),)
        elif name == "MTIR":
            regs = ((low.fs, 8 >> low.fsf),)
        elif name in ("DIV", "SQRT", "RSQRT"):
            regs = ((low.ft, 8 >> low.ftf),) + (() if name == "SQRT" else ((low.fs, 8 >> low.fsf),))
        for reg, dest in regs:
            self.read_vf(reg, dest)
        values = {reg: list(self.vf[reg]) for reg in ((low.fs, low.ft) if regs else ())}
        if name in ("DIV", "SQRT", "RSQRT", "WAITQ") and self._q_due > self.cycle:
            self._advance_to(self._q_due)
        return values

    def _lower_vf(self, reg):
        return self._lower_values[reg]

    # --- superior ------------------------------------------------------------------------------
    def _exec_upper(self, up: isa.Upper, pc):
        name = up.name
        self._upper_target = isa_target(up)
        if name == "NOP":
            return
        if name == "?":
            raise Unsupported(f"superior desconhecido no pc {pc}")
        if name == "CLIP":
            self.read_vf(up.ft, 1)
            fs = self.read_vf(up.fs, 14)
            wv = self.vf[up.ft][3]
            limit = unpack(wv)
            magnitude = (wv & 0x7FFFFFFF) if limit[1] else 0
            bits = 0
            for k in range(3):
                v = fs[k]
                key = f_key(v)
                if key > magnitude:
                    bits |= 1 << (2 * k)
                if key < -magnitude:
                    bits |= 2 << (2 * k)
            self._enqueue_tracked(FMAC_LATENCY, "clip", bits)
            return
        if name == "ABS":
            fs = self.read_vf(up.fs, up.dest)
            values = [(c, fs[c] & 0x7FFFFFFF) for c in range(4) if up.dest & (8 >> c)]
            self._enqueue_tracked(FMAC_LATENCY, "vf", up.ft, values)
            return
        if name.startswith(("ITOF", "FTOI")):
            fs = self.read_vf(up.fs, up.dest)
            shift = {"0": 0, "4": 4, "12": 12, "15": 15}[name[4:]]
            conv = f_itof if name.startswith("ITOF") else f_ftoi
            values = [(c, conv(fs[c], shift)) for c in range(4) if up.dest & (8 >> c)]
            self._enqueue_tracked(FMAC_LATENCY, "vf", up.ft, values)
            return
        if name in ("OPMULA", "OPMSUB"):
            self._opmul(up, name == "OPMSUB")
            return
        self._fmac(up, name)

    def _operand_ft(self, up: isa.Upper, suffix: str):
        """Quatro valores do operando ft (ou broadcast / I / Q), ja lidos."""
        if suffix in ("x", "y", "z", "w"):
            comp = "xyzw".index(suffix)
            value = self.read_vf(up.ft, 8 >> comp)[comp]
            return [value] * 4
        if suffix == "i":
            return [self.i] * 4
        if suffix == "q":
            return [self.read_q()] * 4
        return list(self.read_vf(up.ft, up.dest))

    def _fmac(self, up: isa.Upper, name: str):
        match = _FMAC_NAME.fullmatch(name)
        if not match:
            raise Unsupported(f"superior nao implementado: {name}")
        base, acc_flag, suffix = match.groups()
        to_acc = bool(acc_flag)
        ft = self._operand_ft(up, suffix)
        fs = list(self.read_vf(up.fs, up.dest))
        acc = list(self.read_acc()) if base in ("MADD", "MSUB") else None
        mac_z = mac_s = mac_u = mac_o = 0
        results = []
        writes_flags = base not in ("MAX", "MINI")
        for c in range(4):
            bit = 8 >> c
            if not up.dest & bit:
                continue
            a, b = fs[c], ft[c]
            over = under = False
            if base == "ADD":
                value, over, under = f_add(a, b)
            elif base == "SUB":
                value, over, under = f_sub(a, b)
            elif base == "MUL":
                value, over, under = f_mul(a, b)
            elif base in ("MADD", "MSUB") and Options.fused_madd:
                value, over, under = f_fma(acc[c], a, b, base == "MSUB")
            elif base == "MADD":
                prod, o1, u1 = f_mul(a, b)
                value, over, under = f_add(acc[c], prod)
                over, under = over or o1, under or u1
            elif base == "MSUB":
                prod, o1, u1 = f_mul(a, b)
                value, over, under = f_sub(acc[c], prod)
                over, under = over or o1, under or u1
            elif base == "MAX":
                value = flush(a) if f_key(a) >= f_key(b) else flush(b)
            else:  # MINI
                value = flush(a) if f_key(a) <= f_key(b) else flush(b)
            results.append((c, value))
            zero = (value & 0x7FFFFFFF) == 0
            mac_z |= bit if zero else 0
            mac_s |= bit if value >> 31 else 0
            mac_u |= bit if under else 0
            mac_o |= bit if over else 0
        if to_acc:
            self._enqueue_tracked(LOWER_LATENCY, "acc", results)
        else:
            self._enqueue_tracked(FMAC_LATENCY, "vf", up.fd, results)
        if writes_flags:
            mac = mac_z | (mac_s << 4) | (mac_u << 8) | (mac_o << 12)
            low = (STATUS_Z if mac_z else 0) | (STATUS_S if mac_s else 0) | \
                  (STATUS_U if mac_u else 0) | (STATUS_O if mac_o else 0)
            self._enqueue_tracked(FMAC_LATENCY, "flags", mac, low)

    def _opmul(self, up: isa.Upper, subtract: bool):
        fs, ft = list(self.read_vf(up.fs, 14)), list(self.read_vf(up.ft, 14))
        acc = list(self.read_acc()) if subtract else None
        pairs = [(1, 2), (2, 0), (0, 1)]  # (fs, ft) por componente x,y,z
        results, mac_z = [], 0
        for c, (i, j) in enumerate(pairs):
            prod, _o, _u = f_mul(fs[i], ft[j])
            value = f_sub(acc[c], prod)[0] if subtract else prod
            results.append((c, value))
            if (value & 0x7FFFFFFF) == 0:
                mac_z |= 8 >> c
        mac_s = sum(8 >> c for c, v in results if v >> 31)
        if subtract:
            self._enqueue_tracked(FMAC_LATENCY, "vf", up.fd, results)
        else:
            self._enqueue_tracked(LOWER_LATENCY, "acc", results)
        mac = mac_z | (mac_s << 4)
        low = (STATUS_Z if mac_z else 0) | (STATUS_S if mac_s else 0)
        self._enqueue_tracked(FMAC_LATENCY, "flags", mac, low)

    # --- inferior ----------------------------------------------------------------------------
    def _vi(self, reg):
        return self.vi[reg] if reg else 0

    def _set_vi(self, reg, value, latency=LOWER_LATENCY):
        if reg:
            self._enqueue_tracked(latency, "vi", reg, value & 0xFFFF)
            self._last_vi_write = (self.cycle, reg)

    def _vf_write(self, reg, values, latency=LOAD_LATENCY):
        if reg != self._upper_target:
            self._enqueue_tracked(latency, "vf", reg, values)

    def _branch_read(self, *regs):
        cycle, last = self._last_vi_write
        if last in regs and last and cycle == self.cycle - 1:
            self.hazards["vi_escrito_pelo_anterior_lido_por_desvio"] += 1

    def _exec_lower(self, low: isa.Lower, word: int, pc: int):
        name, vi = low.name, self._vi
        it, is_, id_ = low.ft, low.fs, low.fd
        dest = low.dest
        comps = [c for c in range(4) if dest & (8 >> c)]
        if name == "NOP":
            return None
        if name == "?":
            raise Unsupported(f"inferior desconhecido 0x{word:08X} no pc {pc}")
        if name == "LQ":
            row = self.load_qw(vi(is_) + low.imm)
            self._vf_write(it, [(c, row[c]) for c in comps])
        elif name == "SQ":
            src = self._lower_vf(is_)
            target = vi(it) + low.imm
            for c in comps:
                self.store_comp(target, c, src[c])
        elif name in ("LQI", "LQD"):
            address = vi(is_) - (1 if name == "LQD" else 0)
            row = self.load_qw(address)
            self._vf_write(it, [(c, row[c]) for c in comps])
            self._set_vi(is_, address + (1 if name == "LQI" else 0))
        elif name in ("SQI", "SQD"):
            src = self._lower_vf(is_)
            address = vi(it) - (1 if name == "SQD" else 0)
            for c in comps:
                self.store_comp(address, c, src[c])
            self._set_vi(it, address + (1 if name == "SQI" else 0))
        elif name in ("ILW", "ILWR"):
            address = vi(is_) + (low.imm if name == "ILW" else 0)
            row = self.load_qw(address)
            if comps:
                self._set_vi(it, row[comps[0]] & 0xFFFF)
        elif name in ("ISW", "ISWR"):
            address = vi(is_) + (low.imm if name == "ISW" else 0)
            for c in comps:
                self.store_comp(address, c, vi(it))
        elif name == "IADDIU":
            self._set_vi(it, vi(is_) + low.imm)
        elif name == "ISUBIU":
            self._set_vi(it, vi(is_) - low.imm)
        elif name == "IADDI":
            self._set_vi(it, vi(is_) + low.imm)
        elif name == "IADD":
            self._set_vi(id_, vi(is_) + vi(it))
        elif name == "ISUB":
            self._set_vi(id_, vi(is_) - vi(it))
        elif name == "IAND":
            self._set_vi(id_, vi(is_) & vi(it))
        elif name == "IOR":
            self._set_vi(id_, vi(is_) | vi(it))
        elif name == "MOVE":
            src = self._lower_vf(is_)
            self._vf_write(it, [(c, src[c]) for c in comps])
        elif name == "MR32":
            src = self._lower_vf(is_)
            self._vf_write(it, [(c, src[(c + 1) & 3]) for c in comps])
        elif name == "MTIR":
            self._set_vi(it, self._lower_vf(is_)[low.fsf])
        elif name == "MFIR":
            value = vi(is_)
            value = value - 0x10000 if value & 0x8000 else value
            self._vf_write(it, [(c, value & 0xFFFFFFFF) for c in comps])
        elif name in ("DIV", "SQRT", "RSQRT"):
            self._divide(name, low, is_, it)
        elif name == "WAITQ":
            pass  # a espera ja aconteceu em _issue_lower
        elif name == "XTOP":
            self._set_vi(it, self.top)
        elif name == "XITOP":
            self._set_vi(it, self.itop)
        elif name == "XGKICK":
            self._xgkick(vi(is_), pc)
        elif name in ("FCEQ", "FCSET", "FCAND", "FCOR", "FCGET", "FSEQ", "FSSET", "FSAND", "FSOR",
                      "FMEQ", "FMAND", "FMOR"):
            self._flag_instruction(low, name)
        elif name in ("B", "BAL", "JR", "JALR", "IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ"):
            return self._branch(low, name, pc)
        else:
            raise Unsupported(f"inferior nao implementado: {name} (pc {pc})")
        return None

    def _divide(self, name, low, is_, it):
        fs = self._lower_vf(is_)[low.fsf]
        ft = self._lower_vf(it)[low.ftf]
        if name == "DIV":
            bits, status = f_div(fs, ft)
        elif name == "SQRT":
            bits, status = f_sqrt(ft)
        else:
            bits, status = f_rsqrt(fs, ft)
        self._enqueue_tracked(DIV_LATENCY[name], "q", bits, status)

    def _xgkick(self, address, pc):
        packets, _pending = gs.split_packets(bytes(self.mem), wrap_qwords=DATA_QWORDS, start=address & 0x3FF,
                                             only_first=True, max_qwords=DATA_QWORDS)
        data = packets[0] if packets else b""
        if len(data) > DATA_QWORDS * 16 // 2:  # um pacote real nunca ocupa mais que metade da memoria
            data = b""                         # (o buffer e duplo); NLOOP gigante = ponteiro invalido
            packets = []
        first_word = (address & 0x3FF) * 4
        written = bytes(1 if (first_word + i) % (DATA_QWORDS * 4) in self.written else 0
                        for i in range(len(data) // 4))
        self.xgkicks.append(Xgkick(pc, self.cycle, address & 0x3FF, data, bool(packets), written))

    def _flag_instruction(self, low, name):
        mac, status, clip = self.read_flags()
        it, is_, imm = low.ft, low.fs, low.imm
        if name == "FCAND":
            self._set_vi(1, 1 if clip & imm else 0)
        elif name == "FCEQ":
            self._set_vi(1, 1 if clip == imm else 0)
        elif name == "FCOR":
            self._set_vi(1, 1 if (clip | imm) == 0xFFFFFF else 0)
        elif name == "FCSET":
            self.clip = imm & 0xFFFFFF
        elif name == "FCGET":
            self._set_vi(it, clip & 0xFFF)
        elif name == "FSAND":
            self._set_vi(it, status & imm)
        elif name == "FSEQ":
            self._set_vi(it, 1 if (status & 0xFFF) == imm else 0)
        elif name == "FSOR":
            self._set_vi(it, (status | imm) & 0xFFF)
        elif name == "FSSET":
            self.status = (self.status & 0x3F) | (imm & 0xFC0)
        elif name == "FMAND":
            self._set_vi(it, mac & self._vi(is_))
        elif name == "FMEQ":
            self._set_vi(it, 1 if mac == self._vi(is_) else 0)
        elif name == "FMOR":
            self._set_vi(it, mac | self._vi(is_))

    def _branch(self, low, name, pc):
        it, is_ = low.ft, low.fs
        if name in ("IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ", "JR", "JALR"):
            self._branch_read(it, is_)
        a, b = self._vi(is_), self._vi(it)
        signed = a - 0x10000 if a & 0x8000 else a
        target = (pc + 1 + low.imm) & 0x7FF
        if name == "B":
            return target
        if name == "BAL":
            self._set_vi(it, pc + 2)
            return target
        if name == "JR":
            return a & 0x7FF
        if name == "JALR":
            self._set_vi(it, pc + 2)
            return a & 0x7FF
        cond = {"IBEQ": a == b, "IBNE": a != b, "IBLTZ": signed < 0, "IBGTZ": signed > 0,
                "IBLEZ": signed <= 0, "IBGEZ": signed >= 0}[name]
        return target if cond else None


def vf_from_bytes(blob: bytes, count=32):
    return [list(struct.unpack_from("<4I", blob, 16 * i)) for i in range(count)]
