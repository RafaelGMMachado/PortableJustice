"""Tipos dos argumentos e do retorno de cada função de decomp/src, tirados da árvore do clang (guardados por conteúdo de arquivo)."""
import json
import re
import subprocess
from collections import Counter
from concurrent.futures import ThreadPoolExecutor

import build


def kind(name):
    name = re.sub(r"\b(const|volatile|restrict)\b", "", name).strip()
    if name.endswith("*") or "(*)" in name or "[" in name:
        return "p"
    if name in ("float", "double", "void"):
        return {"float": "f4", "double": "f8", "void": "void"}[name]
    if "long long" in name:
        return "i8"
    if name.startswith(("struct", "union")):
        return "S"
    return "i1" if "char" in name or "Bool" in name else "i2" if "short" in name else "i4"


def type_of(node):
    found = node.get("type", {})
    return found.get("desugaredQualType") or found.get("qualType", "?")


def parse(path, include):
    done = subprocess.run(["zig", "clang", "-cc1", "-triple", "i686-windows-gnu", "-std=gnu99", "-fgnuc-version=4.2.1", "-include", str(include),
                           "-fsyntax-only", "-ast-dump=json", str(path)], capture_output=True)
    tree = json.loads(done.stdout.decode("utf-8", "replace")).get("inner", [])
    types = {node["name"]: type_of(node) for node in tree if node.get("kind") == "TypedefDecl"}
    found, outside = {}, {}
    for node in tree:
        inner = node.get("inner", [])
        if node.get("kind") == "FunctionDecl" and not any(k["kind"] == "CompoundStmt" for k in inner):
            result = node["type"]["qualType"].split("(")[0].strip()
            outside[node["name"]] = kind(types.get(result, result))
        if node.get("kind") == "FunctionDecl" and node.get("storageClass") != "static" and any(k["kind"] == "CompoundStmt" for k in inner):
            result = node["type"]["qualType"].split("(")[0].strip()
            found[node["name"]] = [[kind(type_of(k)) for k in inner if k["kind"] == "ParmVarDecl"], kind(types.get(result, result))]
    return found, outside


def signatures(repo, workers=3):
    """{endereço: (tipos dos argumentos, tipo do retorno)}, e o mesmo só com o retorno das que não têm C, como a maioria declara."""
    cache = build.CACHE.parent / "signatures2.json"
    known = json.loads(cache.read_text()) if cache.exists() else {}
    include, result, missing = repo / "decomp" / "include" / "host_check.h", {}, []
    for path in sorted((repo / "decomp" / "src").glob("*.c")):
        digest = build.digest_of(path, repo)
        if digest in known:
            result[path] = known[digest]
        else:
            missing.append((path, digest))
    with ThreadPoolExecutor(workers) as pool:
        for (path, digest), found in zip(missing, pool.map(lambda item: parse(item[0], include), missing)):
            result[path] = known[digest] = found
    if missing:
        part = cache.with_suffix(".part")
        part.write_text(json.dumps(known))
        part.replace(cache)
    defined, votes = {}, {}
    for found, outside in result.values():
        defined.update({int(match[1], 16): value for name, value in found.items() if (match := build.NAME.match(name))})
        for name, value in outside.items():
            if match := build.NAME.match(name):
                votes.setdefault(int(match[1], 16), Counter())[value] += 1
    return defined, {at: count.most_common(1)[0][0] for at, count in votes.items() if at not in defined}
