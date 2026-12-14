#!/usr/bin/env python3
"""Confere a saida do interpretador do VU1 (bloco B) contra os pacotes GIF de um dump `.gs` do PCSX2.

Para cada entrada do bloco B reexecutada sobre o savestate, procura no dump os pacotes GIF com a mesma
tag (16 bytes) e o mesmo tamanho e conta quantas das palavras ESCRITAS pelo microcodigo sao iguais.
Igualdade total = o que o XGKICK enviaria e o que o PCSX2 mandou ao GS coincidem (mesmo quadro).
Quadros diferentes aparecem como tags iguais com ST/RGBAQ iguais e XYZ2 deslocado de poucas unidades.
Somente leitura; savestate e dump devem ser da versao fixada do PCSX2 (ver p2s_reader.PCSX2_VERSION).
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gif_stream  # noqa: E402
import gsdump  # noqa: E402
import vu1_check as vc  # noqa: E402

MIN_QWORDS = 4


def dump_packets(dump) -> dict:
    by_tag: dict[bytes, list[bytes]] = {}
    for p in dump.packets:
        if p.kind != 0:  # so transferencias
            continue
        packets, _rest = gif_stream.split_packets(p.data)
        for b in packets:
            by_tag.setdefault(b[:16], []).append(b)
    return by_tag


def compare(state, dump):
    by_tag = dump_packets(dump)
    rows = []
    for pc in vc.entry_pcs(state["micro"]):
        _machine, result = vc.run_entry(state["micro"], state, pc)
        for kick in result.xgkicks:
            if not kick.closed or not any(kick.written) or len(kick.data) < MIN_QWORDS * 16:
                continue
            tag = gif_stream.parse_tag(*struct.unpack("<QQ", kick.data[:16]))
            same = [b for b in by_tag.get(kick.data[:16], []) if len(b) == len(kick.data)]
            written = [i for i in range(len(kick.data) // 4) if kick.written[i]]
            best = max((sum(kick.data[4 * i:4 * i + 4] == b[4 * i:4 * i + 4] for i in written) for b in same),
                       default=0)
            rows.append((pc, len(kick.data) // 16, tag.nloop, tag.nreg, len(same), best, len(written)))
    return rows


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("savestate", type=Path)
    ap.add_argument("dump", type=Path)
    a = ap.parse_args(argv)
    rows = compare(vc.load_state(a.savestate), gsdump.load(a.dump))
    print("pc\tqwords\tnloop\tnreg\tmesma_tag_no_dump\tpalavras_iguais\tpalavras_escritas")
    for r in rows:
        print("\t".join(map(str, r)))
    exact = sum(1 for r in rows if r[6] and r[5] == r[6])
    print(f"pacotes conferidos: {len(rows)}; identicos ao dump: {exact}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
