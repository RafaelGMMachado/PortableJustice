"""Os nomes das funções do jogo, quase todos tirados do próprio executável: python tools/function_names.py [--check | --code]

Grava decomp/config/function_names.tsv: endereço, nome, de onde o nome veio e o que se sabe. Três fontes são originais:
- as tabelas {nome, função} dos comandos de script: o comando `sin1000` é a função script_sin1000;
- as tarefas do laço do jogo, que ele registra com um nome: "deathTask" é a função task_deathTask;
- as classes do C++. Cada uma tem uma função que devolve o seu tipo, com o nome e a classe mãe, e essa função está na tabela de métodos da classe.
  O nome da classe é o original; o do método não existe no executável, e aqui é a posição na tabela (Blocker_v12), ou o que ele faz quando dá para
  saber: `type`, `construct` e `destroy`.
Um método herdado leva o nome da classe mais alta que o tem na mesma posição. Uma função usada por classes sem parentesco fica sem nome.
A quarta fonte é decomp/config/function_names_chosen.tsv, escrito à mão para as que o port usa e não têm nome no executável: `library`, o nome que a função
tem na biblioteca de onde veio (lib_ evita trocar o da biblioteca do PC), e `chosen`, um nome nosso, pelo que se lê no C.

Os nomes são apelidos: decomp/include/function_names.h liga cada um ao FUN_xxxxxxxx, que continua sendo o símbolo e o nome do arquivo. O compilador vê o
mesmo de antes, e as duas formas valem no C. --code troca os FUN_ do código pelos nomes, menos em comentários, textos e linhas do pré-processador;
`plain` faz o caminho de volta, para as ferramentas que leem o C como texto."""
import argparse
import bisect
import functools
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ELF = ROOT / "local-data/build/ee-entry/SLUS_213.04"
OUT = ROOT / "decomp/config/function_names.tsv"
CHOSEN = ROOT / "decomp/config/function_names_chosen.tsv"
HEADER = ROOT / "decomp/include/function_names.h"
KEEP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|^[ \t]*\#(?:\\\r?\n|[^\n])*|\b(?:FUN|func)_[0-9A-Fa-f]{8}\b', re.S | re.M)
TOP = re.compile(r"(?:\s*(?:/\*.*?\*/|//[^\n]*))*[ \t]*(?:\r?\n)*", re.S)  # os comentários do começo de um arquivo
AS_TEXT = re.compile(r"^[ \t]*#[ \t]*define\b(?:\\\r?\n|[^\n#])*#", re.M)  # uma macro que faz texto do que recebe: ali o nome não pode mudar
CODE_FOLDERS = ("decomp/src", "port/app", "port/game")
TEXT_READ = {"libc.cpp"}  # tools/game_image/compare.py procura os FUN_ no texto dele
CODE, END, GP = 0x100000, 0x3A4D00, 0x3FECF0
ADD_TASK = 0x148240  # (função, prioridade, nome, o que ela é)
NO_BASE, ONE_BASE, BASES = 0x345C30, 0x345C10, 0x345BE8  # preenchem o tipo de uma classe sem mãe, com uma e com várias


def readable(text):
    """O nome de uma classe como o g++ guardou: 7Blocker (Blocker); Q24boss8WMLeader, dentro de outra (boss_WMLeader); t6DArray1ZP9DataTable, com
    parâmetros (DArray_DataTable). None: não é um nome."""
    def one(at):
        while text[at] in "PRC":  # ponteiro, referência, const
            at += 1
        if text[at] == "Q":
            parts, at, count = [], at + 2, int(text[at + 1])
            for _ in range(count):
                part, at = one(at)
                parts.append(part)
            return "_".join(parts), at
        if text[at] == "t":
            name, at = one(at + 1)
            count, at = int(text[at]), at + 1
            for _ in range(count):
                if text[at] == "Z":
                    part, at = one(at + 1)
                else:  # um número: o tipo e o valor
                    part = re.match(r"\d+", text[at + 1:])[0]
                    at += 1 + len(part)
                name += "_" + part
            return name, at
        if text[at].isdigit():
            size = re.match(r"\d+", text[at:])[0]
            at += len(size)
            return text[at:at + int(size)], at + int(size)
        return {"c": "char", "i": "int", "f": "float"}[text[at]], at + 1
    try:
        name, at = one(0)
    except (IndexError, KeyError, TypeError, ValueError):
        return None
    return name if at == len(text) and text[0] in "Qt123456789" and re.fullmatch(r"[A-Za-z_]\w*", name) else None


class Program:
    def __init__(self, elf=ELF):
        self.data = elf.read_bytes()
        start, count = struct.unpack_from("<I", self.data, 28)[0], struct.unpack_from("<H", self.data, 44)[0]
        parts = (struct.unpack_from("<8I", self.data, start + 32 * i) for i in range(count))
        self.parts = [(part[2], part[4], part[1]) for part in parts if part[0] == 1]
        listed = (ROOT / "decomp/config/symbol_addrs.txt").read_text(encoding="utf-8")
        self.symbols = {int(at, 16): name for name, at in re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);.*type:func", listed, re.M)}
        methods = {function for _, (delta, index, function) in self.pairs("<hhI") if index == 0 and -4096 < delta <= 0 and CODE <= function < END and function % 4 == 0}
        self.starts = sorted(methods | {at for at in self.symbols if CODE <= at < END})

    def offset(self, at):
        return next((offset + at - start for start, size, offset in self.parts if start <= at < start + size), None)

    def text(self, at, pattern=re.compile(rb"([A-Za-z_]\w*)\0")):
        offset = self.offset(at) if at else None
        return offset and pattern.match(self.data, offset)

    def task_names(self):
        for start in self.starts:
            for target, function, _, name in self.run(start)[0]:
                found = target == ADD_TASK and function and self.text(name, re.compile(rb"([A-Za-z][A-Za-z ]*)(?: \([^\0]*)?\0"))
                if found:
                    yield function, "task_" + found[1].decode().replace(" ", "_")

    def pairs(self, format_="<2I"):
        for start, size, offset in self.parts:
            for i in range(0, size - 7, 4):
                if start + i >= END:
                    yield start + i, struct.unpack_from(format_, self.data, offset + i)

    def run(self, start):
        """Percorre uma função em linha reta. Devolve as chamadas (alvo, a0, a1, a2), o que ela grava com endereço conhecido, (endereço, em que posição do próprio objeto),
        o tamanho e se ela testa o bit 0 do segundo argumento, que num destruidor manda liberar a memória."""
        i = bisect.bisect_right(self.starts, start)
        end = self.starts[i] if i < len(self.starts) else start + 0x400
        known, same, second, calls, stores, target, frees = {28: GP}, {4}, {5}, [], [], None, False
        for at in range(start, end, 4):
            word, = struct.unpack_from("<I", self.data, self.offset(at))
            op, rs, rt, rd, low = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31, word & 0xFFFF
            low = low - 0x10000 if low & 0x8000 else low
            called, target = target, (word & 0x3FFFFFF) << 2 if op == 3 else None
            frees |= op == 12 and rs in second and low == 1
            if op == 15:
                known[rt] = (low & 0xFFFF) << 16
                same.discard(rt), second.discard(rt)
            elif op == 9:  # addiu
                value = known[rs] + low & 0xFFFFFFFF if rs in known else None
                known.pop(rt, None)
                same.discard(rt), second.discard(rt)
                if value is not None:
                    known[rt] = value
            elif op == 0 and word & 63 in (0x21, 0x25, 0x2D) and not rt:  # move
                value, mine, flags = known.get(rs), rs in same, rs in second
                known.pop(rd, None)
                same.discard(rd), second.discard(rd)
                if value is not None:
                    known[rd] = value
                if mine:
                    same.add(rd)
                if flags:
                    second.add(rd)
            elif op == 0 and word & 63 not in (8, 9) or op in (10, 11, 12, 13, 14, 25) or 32 <= op <= 39 or op in (26, 27, 30, 55):
                gone = rd if op == 0 else rt
                known.pop(gone, None)
                same.discard(gone), second.discard(gone)
            elif op == 43 and rt in known and rs in same:  # sw
                stores.append((known[rt], low))
            if called is not None:
                calls.append((called, known.get(4), known.get(5), known.get(6)))
                for gone in (*range(1, 16), 24, 25):  # o que uma chamada não preserva
                    known.pop(gone, None)
                    same.discard(gone), second.discard(gone)
        return calls, stores, end - start, frees


def script_names(program):
    """As tabelas dos comandos: pares {nome, função} seguidos, terminados por um par vazio."""
    found = {}
    rows = {at: pair for at, pair in program.pairs()}
    good = lambda at: at in rows and CODE <= rows[at][1] < END and rows[at][1] % 4 == 0 and rows[at][0] >= END and program.text(rows[at][0])
    for last in [at - 8 for at, pair in rows.items() if pair == (0, 0) and good(at - 8) and good(at - 16) and good(at - 24)]:
        while good(last):
            name, function = rows[last]
            found.setdefault(function, set()).add(program.text(name)[1].decode())
            last -= 8
    return found


class Classes:
    def __init__(self, program):
        self.names, self.parents, self.tables, self.owners = {}, {}, defaultdict(list), defaultdict(set)
        objects, bases, self.runs = {}, {}, {}
        for start in program.starts:
            calls, stores, size, _ = self.runs[start] = program.run(start)
            for target, mine, name, base in calls[-1:]:
                text = target in (NO_BASE, ONE_BASE, BASES) and program.text(name, re.compile(rb"(\w+)\0"))
                text = text and readable(text[1].decode())
                if text and mine:
                    if target == BASES:  # a lista das mães: o tipo da primeira
                        base, = struct.unpack_from("<I", program.data, program.offset(base))
                    self.names[start], objects[mine], bases[start] = text, start, None if target == NO_BASE else base
        self.parents = {start: objects.get(base) for start, base in bases.items()}
        for at, (delta, index, function) in program.pairs("<hhI"):
            if function in self.names and index == 0 and -4096 < delta <= 0:
                self.tables[function].append((at, self.entries(program, at)))
        self.where = {at: start for start, tables in self.tables.items() for at, _ in tables}
        for start, tables in self.tables.items():
            for _, entries in tables:
                for k, function in enumerate(entries):
                    owner = start
                    for above in self.line(start):
                        if any(k < len(other) and other[k] == function for _, other in self.tables.get(above, ())):
                            owner = above
                    self.owners[function].add((owner, k))

    @staticmethod
    def entries(program, at):
        found = []
        while (offset := program.offset(at)) is not None:
            _, index, function = struct.unpack_from("<hhI", program.data, offset)
            if index or not CODE <= function < END or function % 4:
                break
            found.append(function)
            at += 8
        return found

    def built(self, program, stores, frees):
        """A classe que uma função monta ou desfaz. Ao montar, a tabela da mãe vem antes e a própria por último, na mesma posição; ao desfazer, a
        própria vem primeiro. As das outras posições são de objetos que ficam dentro dele."""
        tables = [(value, place) for value, place in stores if value in self.where or value >= END and program.offset(value) and len(self.entries(program, value)) > 1]
        mine = [value for value, place in tables if place == tables[0][1]]
        return self.where.get(mine[0 if frees else -1]) if mine else None

    def line(self, start):
        while start:
            yield start
            start = self.parents.get(start)


def names(program):
    """{endereço: (nome, fonte, nota)}"""
    found = {at: ("script_" + min(texts), "script", "") for at, texts in script_names(program).items() if len(texts) == 1}
    found.update({function: (name, "task", "") for function, name in program.task_names()})
    classes = Classes(program)
    label = classes.names
    note = lambda start: " : ".join(label[c] for c in classes.line(start))
    wanted = defaultdict(list)
    for start in label:
        wanted[f"{label[start]}_type"].append((start, note(start)))
    for function, owners in classes.owners.items():
        if function in label or len({owner for owner, _ in owners}) > 1:
            continue
        owner, k = min(owners, key=lambda one: one[1])
        own = classes.built(program, *classes.runs[function][1::2]) if function in classes.runs else None
        wanted[f"{label[owner]}_destroy" if owner == own else f"{label[owner]}_v{k}"].append((function, note(owner)))
    for function, (_, stores, _, frees) in classes.runs.items():
        own = classes.built(program, stores, frees)
        if own and function not in classes.owners and function not in label:
            wanted[f"{label[own]}_{'destroy' if frees else 'construct'}"].append((function, note(own)))
    for name, functions in wanted.items():
        for function, text in functions:
            found.setdefault(function, (name if len(functions) == 1 else f"{name}_{function:08x}", "class", text))
    for line in CHOSEN.read_text(encoding="utf-8").splitlines():
        if line[0] != "#":
            at, name, source = line.split("\t")
            found.setdefault(int(at, 16), (name, source, ""))
    return found


def content(rows):
    lines = "".join(f"0x{at:08x}\t{name}\t{source}\t{note}\n" for at, (name, source, note) in sorted(rows.items()))
    return "# endereço\tnome\tfonte\tclasse e as de cima; gerado por tools/function_names.py\n" + lines


def header(rows, program):
    lines = "".join(f"#define {name} {program.symbols.get(at) or f'func_{at:08X}'}\n" for at, (name, _, _) in sorted(rows.items()))
    return ("/* Gerado por tools/function_names.py. NAO EDITE A MAO. Os nomes das funcoes, que no C sao apelidos dos FUN_. */\n"
            "#ifndef FUNCTION_NAMES_H\n#define FUNCTION_NAMES_H\n" + lines + "#endif\n")


@functools.lru_cache(maxsize=1)
def aliases():
    """{nome: símbolo}, do cabeçalho."""
    return dict(re.findall(r"^#define (\w+) ((?:FUN|func)_\w+)$", HEADER.read_text(encoding="utf-8"), re.M)) if HEADER.exists() else {}


def named(text, include):
    """O código com os nomes, e a linha que inclui o cabeçalho depois dos comentários do começo."""
    if AS_TEXT.search(text):
        return text
    symbols = {symbol: name for name, symbol in aliases().items()}
    out = KEEP.sub(lambda found: symbols.get(found[0], found[0]), text)
    if out == text or include in text:
        return out
    top = TOP.match(out).end()
    return out[:top] + include + ("\r\n" if "\r\n" in text else "\n") + out[top:]


def plain(text):
    """O contrário de `named`."""
    text = re.sub(r'^#include "[./\w]*function_names\.h"\r?\n', "", text, flags=re.M)
    return re.sub(r"\b[A-Za-z_]\w*\b", lambda found: aliases().get(found[0], found[0]), text)


def rename_code():
    changed = 0
    for folder in CODE_FOLDERS:
        up = "../include" if folder == "decomp/src" else "../../decomp/include"
        for path in sorted((ROOT / folder).iterdir()):
            if path.suffix in (".c", ".cpp", ".hpp") and path.name not in TEXT_READ:
                raw = path.read_bytes().decode("utf-8", "surrogateescape")
                text = named(raw, f'#include "{up}/function_names.h"')
                if text != raw:
                    path.write_bytes(text.encode("utf-8", "surrogateescape"))
                    changed += 1
    return changed


if __name__ == "__main__":
    options = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    options.add_argument("--check", action="store_true", help="só confere se o arquivo está em dia")
    options.add_argument("--code", action="store_true", help="troca os FUN_ do código pelos nomes")
    options = options.parse_args()
    if options.code:
        sys.exit(print(f"{rename_code()} arquivos com os nomes"))
    program = Program()
    rows = names(program)
    for path, text in ((OUT, content(rows)), (HEADER, header(rows, program))):
        if not options.check:
            path.write_text(text, encoding="utf-8", newline="\n")
        elif not path.exists() or path.read_text(encoding="utf-8") != text:
            sys.exit(f"{path.name} não está em dia")
    print(f"{len(rows)} funções com nome")
