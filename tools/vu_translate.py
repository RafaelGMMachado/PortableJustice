#!/usr/bin/env python3
"""Traduz os microprogramas da VU do jogo para C++ (contas em port/graphics/vu_ops.hpp).

O microcódigo é lido do ELF do usuário, na hora de montar o port; o C++ gerado fica em local-data/, fora do git.

O resultado é o de port/graphics/vu1_interp.cpp. O que torna isso possível em código direto: todo registrador lido espera a escrita pendente, então
vale sempre o último valor; só as flags e o Q podem ser lidos antes da hora, e o ciclo em que cada um muda é calculado aqui, na tradução. Um trecho
alcançado com esperas diferentes ganha uma cópia para cada caso.
"""
from __future__ import annotations

import argparse
import os
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gfx_census  # noqa: E402
import vu1_blockb  # noqa: E402
import vu_isa  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / "local-data" / "target" / "SLUS_213.04"
LUMP = ROOT / "local-data" / "extracted-run1" / "GAME" / "DATA" / "VU.LMP;1"
LUMP_ENTRIES = {"vu1floor.bin": (0, 2), "vu1map.bin": (0, 2), "vu1swoosh.bin": (0,)}  # em pares, a partir do começo de cada um
MICRO_PAIRS = 2048
VU1_ENTRIES = range(76)  # o bloco fixo começa com uma tabela de desvios; o jogo chama os pares dela, e nem sempre o do desvio (23)
CAPE_START = 0x003A3D20
CAPE_ENTRIES = (0x0, 0x190, 0x320, 0x420, 0x520, 0x6F0, 0x8C8, 0xA88, 0xBE8, 0xE38, 0xED8)  # os vcallms do jogo, em bytes
NOP_PAIR = (0x8000033C, 0x000002FF)

BRANCHES = ("IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ")


class Error(Exception):
    pass


def lanes(dest):
    """dest da VU (bit 3 = x) -> máscara do SSE (bit 0 = x)."""
    return sum(1 << c for c in range(4) if dest & (8 >> c))


class State:
    """O que ainda não chegou ao destino, em ciclos a partir de agora."""

    def __init__(self, due=(), pending=()):
        self.now = 0
        self.due = {(reg, c): at for reg, c, at in due}  # campo de VF -> ciclo em que pode ser lido
        self.pending = list(pending)                     # (ciclo, tipo, variável): clip, q e mac

    def key(self):
        due = tuple(sorted((reg, c, at - self.now) for (reg, c), at in self.due.items() if at > self.now))
        return due, tuple((at - self.now, kind) for at, kind, _ in self.pending)


class Translator:
    def __init__(self, code, entries, name, first=0):
        self.first, self.name = first, name
        self.micro = micro = [NOP_PAIR] * first + code
        self.upper = [vu_isa.decode_upper(pair[1]) for pair in micro]
        self.lower = [None if pair[1] & vu_isa.UPPER_I else vu_isa.decode_lower(pair[0]) for pair in micro]
        for pc, low in enumerate(self.lower):
            if low and low.name == "FSAND" and low.imm & ~3:
                raise Error(f"par {pc}: FSAND lê outra flag além de zero e sinal")
        self.reads_mac = any(low and low.name in ("FMAND", "FSAND") for low in self.lower)
        self.returns = [pc + 2 for pc, low in enumerate(self.lower) if low and low.name in ("BAL", "JALR")]
        after_end = [pc + 2 for pc, up in enumerate(self.upper) if up.e and pc + 2 < len(micro)]
        self.entries = sorted({*entries, *after_end})
        self.leaders = {*self.entries, *self.returns}
        for pc, low in enumerate(self.lower):
            if low and (low.name in BRANCHES or low.name in ("B", "BAL")):
                self.leaders.add((pc + 1 + low.imm) & 0x7FF)
        self.versions, self.queue = {}, []
        self.lines = []

    # --- trechos
    def label(self, pc, state):
        """O nome do trecho que começa em pc com essas esperas; passa as pendências para as variáveis fixas."""
        key = (pc, state.key())
        if key not in self.versions:
            self.versions[key] = f"L{pc}_{sum(1 for k in self.versions if k[0] == pc)}"
            self.queue.append(key)
        return self.versions[key]

    def jump(self, pc, state):
        if not self.first <= pc < len(self.micro):
            raise Error(f"desvio para fora do microprograma: {pc}")
        moves = "".join(f"slot{i} = {variable}; " for i, (_, _, variable) in enumerate(state.pending) if variable != f"slot{i}")
        # Uma pendência que já está em outra vaga pode ser pisada: copia antes.
        if sum(1 for i, (_, _, v) in enumerate(state.pending) if v.startswith("slot") and v != f"slot{i}"):
            first = " ".join(f"const uint32_t m{i} = {v};" for i, (_, _, v) in enumerate(state.pending))
            moves = "{ " + first + " " + " ".join(f"slot{i} = m{i};" for i in range(len(state.pending))) + " } "
        return f"{{ {moves}goto {self.label(pc, state)}; }}"

    def translate(self):
        for pc in self.entries:
            self.label(pc, State())
        starts = "".join(f"    case {pc}: goto {self.versions[(pc, State().key())]};\n" for pc in self.entries)
        body = []
        while self.queue:
            pc, (due, pending) = self.queue.pop()
            state = State(due, [(at, kind, f"slot{i}") for i, (at, kind) in enumerate(pending)])
            self.lines = []
            self.count = 0
            self.block(pc, state)
            body.append(f"{self.versions[(pc, (due, pending))]}: {{\n" + "".join(f"    {line}\n" for line in self.lines) + "}\n")
        slots = max([len(key[1][1]) for key in self.versions] or [0])
        self.slots = slots
        return self.text(starts, body, slots)

    # --- tempo
    def advance(self, state, cycle):
        """Passa para o ciclo dado e entrega o que ficou pronto."""
        state.now = max(state.now, cycle)
        ready = [p for p in state.pending if p[0] <= state.now]
        state.pending = [p for p in state.pending if p[0] > state.now]
        for _, kind, variable in sorted(ready, key=lambda p: p[0]):
            self.lines.append(f"clip = (clip << 6 | {variable}) & 0xFFFFFF;" if kind == "clip" else f"{kind} = {variable};")

    def wait(self, state, reg, dest):
        due = max([state.due.get((reg, c), 0) for c in range(4) if dest & (8 >> c)] or [0])
        if due > state.now:
            self.advance(state, due)

    def later(self, state, latency, kind, expression):
        self.count += 1
        self.lines.append(f"const uint32_t p{self.count} = {expression};")
        state.pending.append((state.now + latency, kind, f"p{self.count}"))

    def flags(self, state, mask, result):
        if self.reads_mac:
            self.later(state, 4, "mac", f"flags<{mask}>({result})")

    @staticmethod
    def wrote(state, reg, dest):
        for c in range(4):
            if reg and dest & (8 >> c):
                state.due[(reg, c)] = state.now + 4

    # --- um trecho: até um desvio, o fim ou o começo de outro
    def block(self, pc, state):
        first, leave, end = pc, None, False
        while True:
            if pc != first and pc in self.leaders and leave is None and not end:
                self.lines.append(self.jump(pc, state))
                return
            if pc >= len(self.micro):
                raise Error("o microprograma passa do fim")
            taken = self.pair(pc, state)
            stop = self.upper[pc].e
            if (leave is not None or end) and (taken or stop):
                raise Error(f"par {pc}: desvio ou fim na vaga de outro desvio")
            self.advance(state, state.now + 1)
            if end:
                self.advance(state, max([p[0] for p in state.pending] or [0]))
                self.lines.append(f"next = {pc + 1};")
                self.lines.append("goto finish;")
                return
            if leave is not None:
                kind, target = leave
                if kind == "sempre":
                    self.lines.append(self.jump(target, state))
                    return
                if kind == "registrador":
                    self.lines.append("switch (target) {")
                    for place in self.returns:
                        self.lines.append(f"case {place}: {self.jump(place, state)}")
                    self.lines.append("default: return -1;")
                    self.lines.append("}")
                    return
                self.lines.append(f"if (taken) {self.jump(target, state)}")
                leave = None
                self.lines.append(self.jump(pc + 1, state))
                return
            leave, end = taken, stop
            pc += 1

    def pair(self, pc, state):
        up, low = self.upper[pc], self.lower[pc]
        say = self.lines.append
        say(f"// {pc}: {vu_isa.disassemble(*self.micro[pc])}")
        if low:
            self.issue(low, state)
        upper_write = self.run_upper(up, state, pc)
        taken = lower_write = None
        if low:
            taken, lower_write = self.run_lower(low, state, pc)
        target = upper_write[0] if upper_write else 0
        if target == "acc":
            target = 0
        if upper_write:
            self.commit(state, *upper_write)
        # Os dois lados do par no mesmo registrador: vale o superior.
        if lower_write and not (target and lower_write[0] == target):
            self.commit(state, *lower_write)
        if not low:
            say(f"i = 0x{self.micro[pc][0]:08X}u;")
        return taken

    def commit(self, state, reg, dest, value):
        if reg == 0 or not dest:
            return
        name = "acc" if reg == "acc" else f"vf{reg}"
        mask = lanes(dest)
        self.lines.append(f"{name} = {value};" if mask == 15 else f"{name} = _mm_blend_ps({name}, {value}, {mask});")
        if reg != "acc":
            self.wrote(state, reg, dest)

    def issue(self, low, state):
        name = low.name
        if name in ("SQ", "SQI", "SQD", "MOVE"):
            self.wait(state, low.fs, low.dest)
        elif name == "MR32":
            self.wait(state, low.fs, low.dest >> 1 | (low.dest & 1) << 3)
        elif name == "MTIR":
            self.wait(state, low.fs, 8 >> low.fsf)
        elif name in ("DIV", "SQRT", "RSQRT", "WAITQ"):
            if name != "WAITQ":
                self.wait(state, low.ft, 8 >> low.ftf)
            if name in ("DIV", "RSQRT"):
                self.wait(state, low.fs, 8 >> low.fsf)
            due = max([at for at, kind, _ in state.pending if kind == "q"] or [0])
            if due > state.now:
                self.advance(state, due)
        # Guarda os VF que o inferior lê, de antes do par.
        if name in ("SQ", "SQI", "SQD", "MOVE", "MR32", "MTIR", "DIV", "RSQRT"):
            self.count += 1
            self.lines.append(f"const V s{self.count} = vf{low.fs};")
            self.source = f"s{self.count}"
        if name in ("DIV", "SQRT", "RSQRT"):
            self.count += 1
            self.lines.append(f"const V s{self.count} = vf{low.ft};")
            self.other = f"s{self.count}"

    def run_upper(self, up, state, pc):
        name = up.name
        if name == "NOP":
            return None
        if name == "?":
            raise Error(f"par {pc}: instrução superior desconhecida")
        mask = lanes(up.dest)
        self.count += 1
        result = f"u{self.count}"
        if name == "CLIP":
            self.wait(state, up.ft, 1)
            self.wait(state, up.fs, 14)
            self.later(state, 4, "clip", f"clipTest(vf{up.fs}, splat<3>(vf{up.ft}))")
            return None
        if name == "ABS" or name.startswith(("ITOF", "FTOI")):
            self.wait(state, up.fs, up.dest)
            call = "absolute" if name == "ABS" else f"{'toFloat' if name[0] == 'I' else 'toInt'}<{name[4:]}>"
            self.lines.append(f"const V {result} = {call}(vf{up.fs});")
            return up.ft, up.dest, result
        if name in ("OPMULA", "OPMSUB"):
            self.wait(state, up.fs, 14)
            self.wait(state, up.ft, 14)
            operands = f"crossA(vf{up.fs}), crossB(vf{up.ft})"
            self.lines.append(f"const V {result} = " + (f"mul<7>({operands});" if name == "OPMULA" else f"msub<7>(acc, {operands});"))
            self.flags(state, 7, result)
            return ("acc" if name == "OPMULA" else up.fd), 14, result
        base, suffix = (name[:-1], name[-1]) if name[-1] in "xyzwiq" else (name, "")
        to_acc = base.endswith("A") and base not in ("A",)
        family = base[:-1] if to_acc else base
        if suffix in "xyzw" and suffix:
            c = "xyzw".index(suffix)
            self.wait(state, up.ft, 8 >> c)
            right = f"splat<{c}>(vf{up.ft})"
        elif suffix == "i":
            right = "constant(i)"
        elif suffix == "q":
            right = "constant(q)"
        else:
            self.wait(state, up.ft, up.dest)
            right = f"vf{up.ft}"
        self.wait(state, up.fs, up.dest)
        left = f"vf{up.fs}"
        call = {"ADD": f"add<{mask}>({left}, {right})", "SUB": f"sub<{mask}>({left}, {right})", "MUL": f"mul<{mask}>({left}, {right})",
                "MADD": f"madd<{mask}>(acc, {left}, {right})", "MSUB": f"msub<{mask}>(acc, {left}, {right})",
                "MAX": f"maximum({left}, {right})", "MINI": f"minimum({left}, {right})"}[family]
        self.lines.append(f"const V {result} = {call};")
        if family not in ("MAX", "MINI"):
            self.flags(state, mask, result)
        return ("acc" if to_acc else up.fd), up.dest, result

    def run_lower(self, low, state, pc):
        """(desvio, escrita em VF)"""
        name, it, is_, id_, mask = low.name, low.ft, low.fs, low.fd, lanes(low.dest)
        say = self.lines.append

        def vi(reg):
            return f"vi{reg}" if reg else "0u"

        def put(reg, value):
            if reg:
                say(f"vi{reg} = ({value}) & 0xFFFF;")

        def fresh(kind, value):
            self.count += 1
            say(f"const {kind} t{self.count} = {value};")
            return f"t{self.count}"

        if name == "NOP" or name == "WAITQ":
            return None, None
        if name in ("LQ", "LQI", "LQD"):
            address = vi(is_) + (f" + {low.imm}" if name == "LQ" else " - 1" if name == "LQD" else "")
            value = fresh("V", f"load(memory, {address})")
            if name != "LQ":
                put(is_, f"{vi(is_)} {'+' if name == 'LQI' else '-'} 1")
            return None, (it, low.dest, value)
        if name in ("SQ", "SQI", "SQD"):
            address = vi(it) + (f" + {low.imm}" if name == "SQ" else " - 1" if name == "SQD" else "")
            if mask:
                say(f"store<{mask}>(memory, {address}, {self.source});")
            if name != "SQ":
                put(it, f"{vi(it)} {'+' if name == 'SQI' else '-'} 1")
            return None, None
        if name in ("ILW", "ILWR"):
            c = next(c for c in range(4) if mask >> c & 1)
            put(it, f"field<{c}>(load(memory, {vi(is_)} + {low.imm if name == 'ILW' else 0}))")
            return None, None
        if name in ("ISW", "ISWR"):
            say(f"store<{mask}>(memory, {vi(is_)} + {low.imm if name == 'ISW' else 0}, constant({vi(it)}));")
            return None, None
        if name in ("IADDIU", "IADDI", "ISUBIU"):
            put(it, f"{vi(is_)} {'-' if name == 'ISUBIU' else '+'} {low.imm}")
            return None, None
        if name in ("IADD", "ISUB", "IAND", "IOR"):
            put(id_, f"{vi(is_)} {dict(IADD='+', ISUB='-', IAND='&', IOR='|')[name]} {vi(it)}")
            return None, None
        if name == "MOVE":
            return None, (it, low.dest, self.source)
        if name == "MR32":
            return None, (it, low.dest, f"rotate({self.source})")
        if name == "MTIR":
            put(it, f"field<{low.fsf}>({self.source})")
            return None, None
        if name == "MFIR":
            return None, (it, low.dest, fresh("V", f"constant(static_cast<uint32_t>(static_cast<int16_t>({vi(is_)})))"))
        if name in ("DIV", "SQRT", "RSQRT"):
            bottom = f"field<{low.ftf}>({self.other})"
            if name == "SQRT":
                self.later(state, 7, "q", f"squareRoot({bottom})")
            else:
                call, latency = ("divide", 7) if name == "DIV" else ("inverseRoot", 13)
                self.later(state, latency, "q", f"{call}(field<{low.fsf}>({self.source}), {bottom})")
            return None, None
        if name in ("XTOP", "XITOP"):
            put(it, "registers.top" if name == "XTOP" else "registers.itop")
            return None, None
        if name == "XGKICK":
            say(f"kick(context, {vi(is_)} & 0x3FF);")
            return None, None
        if name in ("FCAND", "FCEQ", "FCOR"):
            put(1, {"FCAND": f"(clip & 0x{low.imm:X}) != 0", "FCEQ": f"clip == 0x{low.imm:X}", "FCOR": f"(clip | 0x{low.imm:X}) == 0xFFFFFF"}[name])
            return None, None
        if name == "FMAND":
            put(it, f"mac & {vi(is_)}")
            return None, None
        if name == "FSAND":
            put(it, " | ".join(text for bit, text in ((1, "((mac & 0x0F) != 0)"), (2, "((mac & 0xF0) != 0) << 1")) if low.imm & bit) or "0")
            return None, None
        if name == "FCSET":
            say(f"clip = 0x{low.imm:X};")
            return None, None
        if name == "FCGET":
            put(it, "clip & 0xFFF")
            return None, None
        if name in ("B", "BAL"):
            if name == "BAL":
                put(it, str(pc + 2))
            return ("sempre", (pc + 1 + low.imm) & 0x7FF), None
        if name in ("JR", "JALR"):
            say(f"const uint32_t target = {vi(is_)} & 0x7FF;")
            if name == "JALR":
                put(it, str(pc + 2))
            return ("registrador", None), None
        if name in BRANCHES:
            a = vi(is_)
            signed = f"static_cast<int16_t>({a})"
            say("const bool taken = " + {"IBEQ": f"{a} == {vi(it)}", "IBNE": f"{a} != {vi(it)}", "IBLTZ": f"{signed} < 0", "IBGTZ": f"{signed} > 0",
                                         "IBLEZ": f"{signed} <= 0", "IBGEZ": f"{signed} >= 0"}[name] + ";")
            return ("se", (pc + 1 + low.imm) & 0x7FF), None
        raise Error(f"par {pc}: {name} não é traduzida")

    def text(self, starts, body, slots):
        digest = 0xCBF29CE484222325
        for pair in self.micro[self.first:]:
            for word in pair:
                digest = (digest ^ word) * 0x100000001B3 & 0xFFFFFFFFFFFFFFFF
        out = ["// Gerado por tools/vu_translate.py a partir do ELF do usuário. Não editar e não publicar.\n", f'#include "{self.header}"\n\n',
               '#pragma clang attribute push(__attribute__((target("sse4.1"))), apply_to = function)\n', "namespace vu {\nnamespace {\n\n",
               "int run(vu1::Registers& registers, uint8_t* memory, int pc, Kick kick, void* context) {\n",
               "const auto vector = [](const uint32_t* from) { return _mm_loadu_ps(reinterpret_cast<const float*>(from)); };\n",
               "const V vf0 = _mm_set_ps(1, 0, 0, 0);\n"]
        out += [f"V vf{i} = vector(registers.vf[{i}]);\n" for i in range(1, 32)]
        out += ["V acc = vector(registers.acc);\n"]
        out += [f"uint32_t vi{i} = registers.vi[{i}] & 0xFFFF;\n" for i in range(1, 16)]
        out += ["uint32_t mac = registers.vi[17], clip = registers.vi[18] & 0xFFFFFF, i = registers.vi[21], q = registers.vi[22];\nint next = 0;\n"]
        out += [f"uint32_t slot{i} = 0;\n" for i in range(slots)]
        out += ["switch (pc) {\n", starts, "    default: return -1;\n}\n", *body, "finish:\n",
                "const auto keep = [](uint32_t* to, V v) { _mm_storeu_ps(reinterpret_cast<float*>(to), v); };\n"]
        out += [f"keep(registers.vf[{i}], vf{i});\n" for i in range(1, 32)]
        out += ["keep(registers.acc, acc);\n"]
        out += [f"registers.vi[{i}] = vi{i};\n" for i in range(1, 16)]
        out += ["registers.vi[17] = mac, registers.vi[18] = clip, registers.vi[21] = i, registers.vi[22] = q;\nreturn next;\n}\n\n}  // namespace\n\n",
                f'extern const Translated {self.name} = {{"{self.name}", {self.first}, {len(self.micro) - self.first}, 0x{digest:016X}ull, run}};\n\n}}  // namespace vu\n',
                "#pragma clang attribute pop\n"]
        return "".join(out)


def micro_of(elf, start):
    """[(inferior, superior)] do microcódigo enviado pela lista de DMA em `start`."""
    parsed = gfx_census.parse_chain(vu1_blockb._ElfWords(Path(elf).read_bytes()), start)
    if parsed is None:
        raise Error(f"não há microcódigo em 0x{start:08X}")
    memory = vu1_blockb.flatten(parsed[1])
    last = max(i for i, pair in enumerate(memory) if pair) + 1
    return [pair or NOP_PAIR for pair in memory[:last]]


def lump_programs(path):
    """{nome: [(inferior, superior)]} de VU.LMP: quantidade e, para cada um, onde estão o nome e os dados e o tamanho."""
    data = Path(path).read_bytes()
    programs = {}
    for i in range(struct.unpack_from("<I", data)[0]):
        name, at, size = struct.unpack_from("<3I", data, 4 + 12 * i)
        programs[data[name:data.index(0, name)].decode()] = [struct.unpack_from("<2I", data, at + 8 * k) for k in range(size // 8)]
    return programs


def generate(out, elf=ELF, lump=LUMP):
    """Grava os arquivos C++ em `out` e devolve a lista deles."""
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    files = []
    jobs = [("kVu1", micro_of(elf, vu1_blockb.BLOCK_B_START), VU1_ENTRIES, 0), ("kCape", micro_of(elf, CAPE_START), [at // 8 for at in CAPE_ENTRIES], 0)]
    for name, code in lump_programs(lump).items():
        # O jogo carrega um de cada vez, encostado no fim da micromemória; o último par é só enchimento.
        first = MICRO_PAIRS - len(code)
        jobs.append(("k" + name[3:-4].capitalize(), code[:-1], [first + at for at in LUMP_ENTRIES[name]], first))
    for name, code, entries, first in jobs:
        translator = Translator(code, entries, name, first)
        translator.header = Path(os.path.relpath(ROOT / "port" / "graphics" / "vu_ops.hpp", out)).as_posix()
        text = translator.translate()
        path = out / f"vu_{name[1:].lower()}.cpp"
        if not path.exists() or path.read_text(encoding="utf-8") != text:
            path.write_text(text, encoding="utf-8", newline="\n")
        files.append(path)
    return files


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("out", type=Path)
    parser.add_argument("--elf", type=Path, default=ELF)
    options = parser.parse_args()
    generate(options.out, options.elf)


if __name__ == "__main__":
    main()
