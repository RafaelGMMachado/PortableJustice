#!/usr/bin/env python3
"""Confere o interpretador C++ (`vu1_tool`) contra o Python (`vu1_interp`) e contra o dump `.gs`.

Para cada savestate: extrai o estado (`vu1_state`), roda as 32 entradas do bloco B nos dois
interpretadores e compara TUDO (ciclos, hazards, pacotes XGKICK, mascara de palavras escritas, VF/VI/ACC,
flags e a memoria de dados final). Mede o tempo por entrada (C++ x Python) e, com `--dump`, procura o pacote
gerado no PATH1 do dump. Somente leitura; nada e escrito em `local-data/` (estados vao para pasta temporaria).

A saida (sem `--tempo`) e deterministica; `--tsv` grava so contagens e um hash da saida normalizada
(nenhum byte do jogo).
"""
from __future__ import annotations

import argparse
import hashlib
import struct
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gif_stream  # noqa: E402
import gsdump  # noqa: E402
import vu1_state as vs  # noqa: E402

MIN_QWORDS = 4
COLUMNS = ("savestate", "entradas", "identicas", "xgkicks", "fechados", "palavras_escritas", "iguais_py_cpp",
           "entrada_mais_palavras", "sha256_saida")


def normalized_digest(results) -> str:
    h = hashlib.sha256()
    for r in results:
        h.update(struct.pack("<7q", r["entry"], r["finished"], r["cycles"], r["steps"], len(r["xgkicks"]),
                             sum(r["hazards"].values()), len(r["error"])))
        for k in r["xgkicks"]:
            h.update(struct.pack("<4q", k["pc"], k["cycle"], k["address"], k["closed"]))
            h.update(k["data"])
            h.update(k["written"])
    return h.hexdigest()


def compare_savestate(exe, path, repeat=0):
    """(linha da tabela, resultados C++, resultados Python, tempos). Os tempos so existem com repeat > 0."""
    with tempfile.TemporaryDirectory(prefix="vu1cmp_") as tmp:
        state_file = vs.extract(path, tmp)
        blob = state_file.read_bytes()
        cpp, err = vs.run_tool(exe, state_file, "auto", dump_state=True, repeat=repeat)
        py_times = []
        py = vs.python_run(blob, "auto", dump_state=True, times=py_times)
    diffs = {c["entry"]: vs.diff_results(c, p) for c, p in zip(cpp, py)}
    identical = sum(1 for d in diffs.values() if not d) if len(cpp) == len(py) else 0
    kicks = sum(len(r["xgkicks"]) for r in cpp)
    closed = sum(k["closed"] for r in cpp for k in r["xgkicks"])
    written = equal = 0
    for c, p in zip(cpp, py):
        for kc, kp in zip(c["xgkicks"], p["xgkicks"]):
            for i, flag in enumerate(kc["written"]):
                if flag:
                    written += 1
                    equal += kc["data"][4 * i:4 * i + 4] == kp["data"][4 * i:4 * i + 4]
    best = max(((sum(k["written"]), r["entry"]) for r in cpp for k in r["xgkicks"] if k["closed"]), default=(0, -1))
    row = (Path(path).name, len(cpp), identical, kicks, closed, written, equal, best[1], normalized_digest(cpp))
    cpp_times = {}
    for line in err.splitlines():
        if "us_por_execucao=" in line:
            cpp_times[int(line.split("entrada=")[1].split()[0])] = float(line.split("us_por_execucao=")[1].split()[0])
    timings = {"cpp_us": cpp_times, "python_us": {r["entry"]: t * 1e6 for r, t in zip(py, py_times)},
               "closed": {r["entry"] for r in cpp if any(k["closed"] for k in r["xgkicks"])}}
    return row, cpp, py, timings


def saved_memory_match(result, saved_data: bytes):
    """(palavras escritas, iguais) do que o C++ escreveu nos pacotes fechados de uma entrada contra a memoria
    do VU1 salva no savestate (mesma conferencia de vu1_check, sem o envenenamento)."""
    written = equal = 0
    for k in result["xgkicks"]:
        if not k["closed"]:
            continue
        base = 16 * k["address"]
        for i, flag in enumerate(k["written"]):
            if flag:
                written += 1
                offset = (base + 4 * i) % len(saved_data)
                equal += k["data"][4 * i:4 * i + 4] == saved_data[offset:offset + 4]
    return written, equal


def dump_match(cpp_results, dump_path):
    """(pacotes fechados com >= MIN_QWORDS conferidos, identicos no dump nas palavras escritas, tamanho do melhor)."""
    dump = gsdump.load(dump_path)
    by_tag = {}
    for p in dump.packets:
        if p.kind == gsdump.TRANSFER and p.value == "PATH1":
            packets, _ = gif_stream.split_packets(p.data)
            for b in packets:
                by_tag.setdefault(b[:16], []).append(b)
    checked = exact = 0
    best = 0
    for r in cpp_results:
        for k in r["xgkicks"]:
            if not k["closed"] or not any(k["written"]) or len(k["data"]) < MIN_QWORDS * 16:
                continue
            checked += 1
            words = [i for i, w in enumerate(k["written"]) if w]
            same = [b for b in by_tag.get(k["data"][:16], []) if len(b) == len(k["data"])]
            if any(all(k["data"][4 * i:4 * i + 4] == b[4 * i:4 * i + 4] for i in words) for b in same):
                exact += 1
                best = max(best, len(k["data"]) // 16)
    return checked, exact, best


def frame_load(dump_path):
    """Pacotes GIF do PATH1 por VSync no dump (o que o VU1 teria de gerar por quadro)."""
    dump = gsdump.load(dump_path)
    per_frame, count, qwords = [], 0, 0
    for p in dump.packets:
        if p.kind == gsdump.TRANSFER and p.value == "PATH1":
            packets, _ = gif_stream.split_packets(p.data)
            count += len(packets)
            qwords += sum(len(b) // 16 for b in packets)
        elif p.kind == gsdump.VSYNC:
            per_frame.append((count, qwords))
            count = qwords = 0
    return per_frame


def print_timing(timing):
    cpp, py, closed = timing["cpp_us"], timing["python_us"], timing["closed"]
    for label, keys in (("todas as entradas", sorted(cpp)), ("entradas que fecharam pacote", sorted(closed))):
        if not keys:
            continue
        c = sum(cpp[k] for k in keys) / len(keys)
        p = sum(py[k] for k in keys) / len(keys)
        print(f"  tempo ({label}, {len(keys)}): C++ {c:.1f} us, Python {p:.0f} us por entrada, {p / c:.0f}x")


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--savestates", type=Path, nargs="+", required=True, help="diretorios com .p2s")
    ap.add_argument("--exe", type=Path, help="vu1_tool.exe pronto (padrao: compila com zig)")
    ap.add_argument("--par", action="append", default=[], metavar="N=DUMP",
                    help="par savestate N <-> dump .gs: confere o pacote do C++ no PATH1 do dump e mostra a carga por quadro")
    ap.add_argument("--tsv", type=Path, help="grava a tabela de contagens (sem bytes do jogo)")
    ap.add_argument("--tempo", type=int, default=0, metavar="N",
                    help="mede o tempo do C++ com N repeticoes por entrada e o do Python (nao e deterministico)")
    args = ap.parse_args(argv)
    exe = args.exe or vs.find_tool()
    if exe is None:
        print("erro: zig nao esta no PATH e nao ha --exe", file=sys.stderr)
        return 1
    files = sorted(p for d in args.savestates for p in Path(d).glob("*.p2s"))
    if not files:
        print("erro: nenhum .p2s", file=sys.stderr)
        return 1
    rows, bad = [], 0
    for path in files:
        row, _cpp, _py, timing = compare_savestate(exe, path, repeat=args.tempo)
        rows.append(row)
        bad += row[1] != row[2]
        print(f"{row[0]}: {row[2]}/{row[1]} entradas identicas; xgkicks {row[3]} (fechados {row[4]}); "
              f"palavras escritas iguais {row[6]}/{row[5]}; entrada com mais palavras pc={row[7]}")
        if args.tempo:
            print_timing(timing)
        for spec in args.par:
            number, _, dump_path = spec.partition("=")
            if row[0].endswith("." + number + ".p2s"):
                checked, exact, best = dump_match(_cpp, dump_path)
                print(f"  dump: {exact}/{checked} pacotes do C++ identicos a um pacote PATH1 do dump "
                      f"(nas palavras escritas; maior: {best} qwords)")
                load = frame_load(dump_path)
                print("  dump: GIF PATH1 por VSync (pacotes, qwords): " + " ".join(f"({a},{b})" for a, b in load))
    if args.tsv:
        lines = ["\t".join(COLUMNS)] + ["\t".join(map(str, r)) for r in rows]
        args.tsv.parent.mkdir(parents=True, exist_ok=True)
        args.tsv.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print(f"savestates: {len(rows)}; com diferenca C++ x Python: {bad}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
