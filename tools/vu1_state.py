#!/usr/bin/env python3
"""Estado do VU1 em arquivo binario para o `vu1_tool` (C++), mais a ponte Python <-> C++.

Extrai do `.p2s` (via `p2s_reader`) a micromemoria, a memoria de dados, VF/VI/ACC e TOP/ITOP e grava
o binario numa pasta temporaria (nunca em `local-data/`); roda o `vu1_tool` e le a saida; roda o
interpretador Python (`vu1_interp`) e devolve a mesma estrutura, para comparar os dois.

Formato do arquivo (little-endian), o mesmo descrito em `port/graphics/vu1_tool.cpp`:
  0 "VU1S" | 4 versao 1 | 8 pc de entrada | 12 TOP | 16 ITOP | 20 reservado
  24 micromemoria 2048 x (lower, upper) | dados 16384 bytes | VF[32] x 4 palavras | VI[32] | ACC (4 palavras)

Somente leitura sobre o savestate. Os binarios gerados contem bytes do jogo: ficam fora do git.
"""
from __future__ import annotations

import argparse
import os
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import p2s_reader as p2s  # noqa: E402
import vu1_check as vc  # noqa: E402
import vu1_interp as vu  # noqa: E402

MAGIC = b"VU1S"
VERSION = 1
HEADER = 24
STATE_SIZE = HEADER + vu.MICRO_INSTRUCTIONS * 8 + vu.DATA_QWORDS * 16 + 32 * 16 + 32 * 4 + 16
MAX_STEPS = vc.MAX_STEPS
EXE_NAME = "vu1_tool.exe"


class StateError(Exception):
    pass


# --------------------------------------------------------------------------------------------
# Arquivo de estado
# --------------------------------------------------------------------------------------------
def pack_state(micro, data, vf=None, vi=None, acc=None, top=0, itop=0, entry=0) -> bytes:
    if len(micro) != vu.MICRO_INSTRUCTIONS:
        raise StateError(f"micromemoria com {len(micro)} instrucoes")
    if len(data) != vu.DATA_QWORDS * 16:
        raise StateError(f"memoria de dados com {len(data)} bytes")
    out = bytearray(MAGIC + struct.pack("<5I", VERSION, entry, top, itop, 0))
    for lower, upper in micro:
        out += struct.pack("<II", lower, upper)
    out += data
    vf = vf or [(0, 0, 0, 0)] * 32
    for row in vf:
        out += struct.pack("<4I", *row)
    regs = list(vi or [])
    regs += [0] * (32 - len(regs))
    out += struct.pack("<32I", *regs[:32])
    out += struct.pack("<4I", *(acc or (0, 0, 0, 0)))
    assert len(out) == STATE_SIZE
    return bytes(out)


def pack_from_savestate_dict(state: dict, entry: int = 0) -> bytes:
    return pack_state(state["micro"], state["data"], state["vf"], state["vi"], state["acc"],
                      state["top"], state["itop"], entry)


def extract(savestate, out_dir=None, entry: int = 0) -> Path:
    """Le o `.p2s` e grava `<out_dir>/<nome>.vu1state`. `out_dir` padrao: pasta temporaria nova.
    Recusa gravar dentro de `local-data/`."""
    if out_dir is None:
        out_dir = tempfile.mkdtemp(prefix="vu1state_")
    out_dir = Path(out_dir)
    if p2s._is_under(out_dir, "local-data"):
        raise StateError("recuso gravar dentro de local-data/ (somente leitura)")
    state = vc.load_state(savestate)
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / (Path(savestate).stem + ".vu1state")
    path.write_bytes(pack_from_savestate_dict(state, entry))
    return path


# --------------------------------------------------------------------------------------------
# Saida do vu1_tool
# --------------------------------------------------------------------------------------------
def find_tool():
    """Caminho do vu1_tool.exe (compila com zig se precisar); None se nao houver compilador."""
    import build_port
    exe = build_port.DEFAULT_OUT / EXE_NAME
    sources = [build_port.GRAPHICS / n for n in ("vu1_interp.cpp", "vu1_interp.hpp", "vu1_tool.cpp")]
    if exe.exists() and all(exe.stat().st_mtime >= s.stat().st_mtime for s in sources):
        return exe
    if build_port.compiler() is None:
        return None
    return build_port.build_tool("vu1_tool")


def run_tool(exe, state_file, entries="auto", dump_state=False, max_steps=MAX_STEPS, repeat=0, options=()):
    """Executa o vu1_tool; devolve (lista de resultados por entrada, texto de stderr)."""
    command = [str(exe), str(state_file), "--entries", entries if isinstance(entries, str) else ",".join(map(str, entries)),
               "--max-steps", str(max_steps), *options]
    if dump_state:
        command.append("--dump-state")
    if repeat:
        command += ["--repeat", str(repeat)]
    done = subprocess.run(command, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if done.returncode:
        raise StateError(f"vu1_tool falhou ({done.returncode}): {done.stderr.strip()}")
    return parse_output(done.stdout), done.stderr


def _kv(line: str) -> dict:
    return dict(token.split("=", 1) for token in line.split()[1:] if "=" in token)


def parse_output(text: str) -> list:
    results, cur, kick = [], None, None
    for line in text.splitlines():
        if line.startswith("entry "):
            head, _, error = line.partition(" error=")
            kv = _kv(head)
            cur = {"entry": int(head.split()[1]), "finished": int(kv["finished"]), "cycles": int(kv["cycles"]),
                   "steps": int(kv["steps"]), "error": error, "xgkicks": []}
            results.append(cur)
        elif line.startswith("hazards "):
            kv = _kv(line)
            cur["hazards"] = {k: int(v) for k, v in kv.items()}
        elif line.startswith("xgkick "):
            kv = _kv(line)
            kick = {"pc": int(kv["pc"]), "cycle": int(kv["cycle"]), "address": int(kv["address"]),
                    "closed": int(kv["closed"]), "data": b"", "written": b""}
            cur["xgkicks"].append(kick)
        elif line.startswith("data "):
            kick["data"] = bytes.fromhex(line[5:])
        elif line == "data":
            kick["data"] = b""
        elif line.startswith("written"):
            kick["written"] = bytes(int(c) for c in line[8:])
        elif line.startswith("pcs"):
            cur["pcs"] = [int(x) for x in line.split()[1:]]
        elif line.startswith("vf"):
            parts = line.split()
            cur.setdefault("vf", {})[int(parts[0][2:])] = tuple(int(x, 16) for x in parts[1:])
        elif line.startswith("vi "):
            cur["vi"] = [int(x, 16) for x in line.split()[1:]]
        elif line.startswith("acc "):
            cur["acc"] = tuple(int(x, 16) for x in line.split()[1:])
        elif line.startswith("regs "):
            cur["regs"] = {k: int(v, 16) for k, v in _kv(line).items()}
        elif line.startswith("mem "):
            cur["mem"] = bytes.fromhex(line[4:])
    return results


# --------------------------------------------------------------------------------------------
# Interpretador Python no mesmo formato
# --------------------------------------------------------------------------------------------
def machine_from_bytes(blob: bytes, options=None):
    """Reconstroi (VU1 Python, pc de entrada) a partir do arquivo de estado (a mesma entrada do C++)."""
    if len(blob) != STATE_SIZE or blob[:4] != MAGIC:
        raise StateError("arquivo de estado invalido")
    entry, top, itop = struct.unpack_from("<3I", blob, 8)
    micro = [struct.unpack_from("<II", blob, HEADER + 8 * i) for i in range(vu.MICRO_INSTRUCTIONS)]
    off = HEADER + vu.MICRO_INSTRUCTIONS * 8
    data = blob[off:off + vu.DATA_QWORDS * 16]
    off += vu.DATA_QWORDS * 16
    vf = [struct.unpack_from("<4I", blob, off + 16 * i) for i in range(32)]
    off += 512
    vi = list(struct.unpack_from("<32I", blob, off))
    acc = struct.unpack_from("<4I", blob, off + 128)
    return micro, data, vf, vi, acc, top, itop, entry


def python_run(blob: bytes, entries, max_steps=MAX_STEPS, dump_state=False, times=None, **options):
    """Roda o interpretador Python; mesma estrutura de `parse_output`. `options`: round_nearest,
    fused_madd, interlock (como em vu1_interp.Options). `times`: lista que recebe os segundos de cada entrada."""
    micro, data, vf, vi, acc, top, itop, entry = machine_from_bytes(blob)
    saved = {k: getattr(vu.Options, k) for k in ("round_nearest", "fused_madd", "interlock")}
    results = []
    try:
        for key, value in options.items():
            setattr(vu.Options, key, value)
        if entries == "auto":
            entries = vc.entry_pcs(micro)
        for pc in entries:
            started = time.perf_counter()
            machine = vu.VU1(micro, data, vf, vi, acc, top=top, itop=itop)
            result = machine.run(pc, max_steps=max_steps)
            if times is not None:
                times.append(time.perf_counter() - started)
            h = result.hazards
            row = {"entry": pc, "finished": int(result.finished), "cycles": result.cycles, "steps": result.steps,
                   "error": result.error,
                   "hazards": {"stall": h["stall_ciclos"], "vf": h["leitura_vf_pendente"],
                               "flag": h["leitura_flag_pendente"], "q": h["leitura_q_pendente"],
                               "vi_branch": h["vi_escrito_pelo_anterior_lido_por_desvio"]},
                   "xgkicks": [{"pc": k.pc, "cycle": k.cycle, "address": k.address, "closed": int(k.closed),
                                "data": k.data, "written": bytes(k.written)} for k in result.xgkicks]}
            if dump_state:
                row["pcs"] = list(result.pcs)
                row["vf"] = {i: tuple(machine.vf[i]) for i in range(32)}
                row["vi"] = list(machine.vi)
                row["acc"] = tuple(machine.acc)
                row["regs"] = {"mac": machine.mac, "status": machine.status, "clip": machine.clip, "q": machine.q,
                               "i": machine.i, "r": machine.r}
                row["mem"] = bytes(machine.mem)
            results.append(row)
    finally:
        for key, value in saved.items():
            setattr(vu.Options, key, value)
    return results


def diff_results(a: dict, b: dict) -> list:
    """Diferencas entre dois resultados da mesma entrada (vazio = identicos)."""
    out = []
    for key in ("finished", "cycles", "steps", "error", "hazards", "pcs", "vf", "vi", "acc", "regs", "mem"):
        if key in a and key in b and a[key] != b[key]:
            out.append(key)
    if len(a["xgkicks"]) != len(b["xgkicks"]):
        out.append("xgkicks")
    else:
        for i, (x, y) in enumerate(zip(a["xgkicks"], b["xgkicks"])):
            for key in x:
                if x[key] != y[key]:
                    out.append(f"xgkick[{i}].{key}")
    return out


# --------------------------------------------------------------------------------------------
def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("extract", help="grava o arquivo de estado do VU1 de um .p2s")
    e.add_argument("savestate", type=Path)
    e.add_argument("--out-dir", type=Path, help="padrao: pasta temporaria nova (nunca local-data/)")
    e.add_argument("--entry", type=int, default=0, help="pc de entrada gravado no arquivo")
    r = sub.add_parser("run", help="extrai e roda o vu1_tool; imprime os pacotes XGKICK em hexadecimal")
    r.add_argument("savestate", type=Path)
    r.add_argument("--entries", default="auto", help="auto (as 32 do bloco B) ou lista de pcs separados por virgula")
    r.add_argument("--exe", type=Path, help="vu1_tool.exe pronto (padrao: compila com zig)")
    args = ap.parse_args(argv)
    try:
        if args.cmd == "extract":
            print(extract(args.savestate, args.out_dir, args.entry))
            return 0
        exe = args.exe or find_tool()
        if exe is None:
            print("erro: zig nao esta no PATH e nao ha --exe", file=sys.stderr)
            return 1
        with tempfile.TemporaryDirectory(prefix="vu1state_") as tmp:
            path = extract(args.savestate, tmp)
            results, _err = run_tool(exe, path, args.entries)
        for res in results:
            for kick in res["xgkicks"]:
                if kick["closed"]:
                    print(f"entrada {res['entry']} xgkick pc={kick['pc']} endereco={kick['address']} "
                          f"qwords={len(kick['data']) // 16}")
                    print(kick["data"].hex())
    except (StateError, p2s.P2sError, OSError) as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
