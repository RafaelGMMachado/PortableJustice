#!/usr/bin/env python3
"""Chamadas que funcionam no console e falham em silêncio no PC, por o arquivo declarar a função diferente da definição.

    python tools/game_image/calls.py [--repo PASTA] [FUN_xxxxxxxx ...]     sem nomes: todos os arquivos

No EE, inteiros e floats vão em registradores separados e cada argumento ocupa um registrador inteiro; um argumento omitido fica com o que já
estava no registrador, e uma struct com mais de 8 bytes vai como ponteiro. No PC tudo vai na pilha, na ordem da declaração. Aponta:
  falta        a chamada passa menos argumentos do que a definição lê
  ordem        inteiros e floats intercalados de outro jeito
  tamanho      32 bits onde a definição tem 64, ou o contrário; struct por valor de um lado e ponteiro do outro
  retorno      usa o retorno de função void, ou com tipo ou tamanho diferente
Não vê as chamadas por ponteiro (métodos virtuais) nem as funções sem C.
"""
import argparse
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build  # noqa: E402
import signatures  # noqa: E402

TRANSPARENT = ("ParenExpr", "StmtExpr")
SMALL = {"i1": 1, "i2": 2, "i4": 4, "p": 4, "i8": 8}


def inner(node):
    return node.get("inner") or []


def callee(node):
    while node.get("kind") in ("ImplicitCastExpr", "ParenExpr", "CStyleCastExpr") and inner(node):
        node = inner(node)[0]
    found = node.get("referencedDecl", {})
    return found["name"] if node.get("kind") == "DeclRefExpr" and found.get("kind") == "FunctionDecl" else None


def is_used(parent, position, used):
    """Se o valor do filho `position` é usado."""
    kind = parent.get("kind")
    if kind in ("CompoundStmt", "LabelStmt", "DefaultStmt"):
        return False
    if kind == "StmtExpr" or kind == "ParenExpr":
        return used
    if kind in ("CaseStmt", "IfStmt", "WhileStmt", "SwitchStmt"):
        return position == 0
    if kind == "DoStmt":
        return position == 1
    if kind == "ForStmt":
        return position == 2
    if kind == "CStyleCastExpr":
        return used and signatures.type_of(parent) != "void"
    if kind == "BinaryOperator" and parent.get("opcode") == ",":
        return used and position == 1
    return True


def parse(path, include):
    """({função: [argumentos com o tamanho das structs, quais são usados, retorno]}, [[quem é chamada, argumentos, retorno, usado]])"""
    command = ["zig", "clang", "-cc1", "-triple", "i686-windows-gnu", "-std=gnu99", "-fgnuc-version=4.2.1", "-include", str(include), "-fsyntax-only",
               "-ast-dump=json"]

    def tree(source, name):
        done = subprocess.run([*command, "-I", str(path.parent), "-x", "c", "-"], input=source, capture_output=True)
        return json.loads(done.stdout.decode("utf-8", "replace"))

    source = path.read_bytes().replace(b'"../include/', b'"' + path.parent.parent.as_posix().encode() + b"/include/")
    top, structs, defined, calls = tree(source, path.name), {}, {}, []
    types = {node["name"]: signatures.type_of(node) for node in inner(top) if node.get("kind") == "TypedefDecl"}

    def kind(node):
        found = signatures.kind(signatures.type_of(node))
        if found == "S":
            name = re.sub(r"\b(const|volatile)\b", "", node["type"]["qualType"]).strip()
            return "S:" + str(structs.setdefault(name, len(structs)))
        return found

    def result(node):
        name = node["type"]["qualType"].split("(")[0].strip()
        return signatures.kind(types.get(name, name))

    def walk(node, used, reads):
        if node.get("kind") == "DeclRefExpr" and node.get("referencedDecl", {}).get("id") in reads:
            reads[node["referencedDecl"]["id"]] = True
        if node.get("kind") == "CallExpr":
            name = callee(inner(node)[0])
            if name:
                calls.append([name, [kind(k) for k in inner(node)[1:]], kind(node), used])
        for position, child in enumerate(inner(node)):
            walk(child, is_used(node, position, used), reads)

    for node in inner(top):
        bodies = [k for k in inner(node) if k.get("kind") == "CompoundStmt"]
        if node.get("kind") == "FunctionDecl" and bodies:
            parameters = [k for k in inner(node) if k["kind"] == "ParmVarDecl"]
            reads = {k["id"]: False for k in parameters}
            walk(bodies[0], False, reads)
            if node.get("storageClass") != "static":
                defined[node["name"]] = [[kind(k) for k in parameters], list(reads.values()), result(node)]
    if structs:
        extra = "".join(f"\nenum {{ size_{i}_ = sizeof({name}) }};" for name, i in structs.items())
        sizes = {}

        def values(node):
            match = re.match(r"size_(\d+)_$", node.get("name", ""))
            if node.get("kind") == "EnumConstantDecl" and match:
                while "value" not in node and inner(node):
                    node = inner(node)[0]
                sizes[match[1]] = int(node.get("value", 99))
            for child in inner(node):
                values(child)
        values(tree(source + extra.encode(), path.name))
        real = lambda name: f"S{sizes.get(name[2:], 99)}" if name.startswith("S:") else name
        for found in defined.values():
            found[0] = [real(k) for k in found[0]]
        for call in calls:
            call[1], call[2] = [real(k) for k in call[1]], real(call[2])
    return defined, calls


def slot(kind):
    """Como o argumento vai: f (float), 4 ou 8 bytes, ou R (struct que no EE vai por ponteiro)."""
    if kind == "f4":
        return "f"
    if kind in ("i8", "f8"):
        return "8"
    if kind[0] == "S":
        return "4" if int(kind[1:]) <= 4 else "8" if int(kind[1:]) <= 8 else "R"
    return "4"


def problem(call, definition):
    """O que está errado numa chamada, ou None."""
    _, given, result, used = call
    wanted, reads, returned = definition
    have, want = [slot(k) for k in given], [slot(k) for k in wanted]
    for group in ("f", "48R"):
        mine = [k for k in have if k in group]
        theirs = [(k, read) for k, read in zip(want, reads) if k in group]
        if any(read for _, read in theirs[len(mine):]):
            return "falta", f"passa ({', '.join(given)}), a definição lê ({', '.join(wanted)})"
    # Um argumento a menos que ninguém lê não faz diferença, se for no fim.
    last = max((i + 1 for i, read in enumerate(reads) if read), default=0)
    if [k == "f" for k in have[:last]] != [k == "f" for k in want[:last]]:
        return "ordem", f"passa ({', '.join(given)}), a definição pede ({', '.join(wanted)})"
    if have[:last] != want[:last]:
        return "tamanho", f"passa ({', '.join(given)}), a definição pede ({', '.join(wanted)})"
    if used and result != returned:
        if returned == "void":
            return "retorno", f"usa como {result} o retorno de uma função void"
        if (result in ("f4", "f8") or returned in ("f4", "f8")) or SMALL.get(result, 0) > SMALL.get(returned, 99) and returned != "p":
            return "retorno", f"lê {result}, a definição devolve {returned}"
    return None


def problems(repo, names=(), workers=3):
    """{arquivo: [(tipo, função chamada, explicação)]}"""
    cache = build.CACHE.parent / "calls.json"
    known = json.loads(cache.read_text()) if cache.exists() else {}
    include, digests, missing = repo / "decomp" / "include" / "host_check.h", {}, []
    for path in sorted((repo / "decomp" / "src").glob("*.c")):
        digests[path] = build.digest_of(path, repo)
        if digests[path] not in known:
            missing.append(path)
    with ThreadPoolExecutor(workers) as pool:
        for path, found in zip(missing, pool.map(lambda item: parse(item, include), missing)):
            known[digests[path]] = found
    if missing:
        part = cache.with_suffix(f".{build.os.getpid()}")
        part.write_text(json.dumps(known))
        part.replace(cache)
    definitions = {name: found for digest in digests.values() for name, found in known[digest][0].items()}
    result = {}
    for path, digest in digests.items():
        if names and path.stem not in names:
            continue
        found = {(kind, call[0], text) for call in known[digest][1] if call[0] in definitions
                 for kind, text in [problem(call, definitions[call[0]]) or (None, None)] if kind}
        if found:
            result[path.stem] = sorted(found)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("--repo", type=Path, default=build.ROOT)
    parser.add_argument("--workers", type=int, default=3)
    options = parser.parse_args()
    found = problems(options.repo.resolve(), set(options.functions), options.workers)
    for name, items in found.items():
        for kind, target, text in items:
            print(f"{name}\t{kind}\t{target}\t{text}")
    print(f"{sum(map(len, found.values()))} problemas em {len(found)} arquivos", file=sys.stderr)
    return int(bool(found))


if __name__ == "__main__":
    sys.exit(main())
