#!/usr/bin/env python3
"""Confere o interpretador do VU1 contra os savestates do PCSX2 (somente leitura).

Para cada savestate: (1) compara a micromemoria do VU1 com o bloco B do ELF; (2) le VIF1/DMA/VU1;
(3) executa cada uma das 32 entradas da tabela de despacho do bloco B a partir do estado salvo
(memoria de dados, VF/VI/ACC/flags, TOP/ITOP) e compara os pacotes GIF que o XGKICK enviaria com a
memoria do VU1 salva pelo PCSX2.

O que a conferencia prova e o que nao prova (ver docs/port/GRAPHICS_RESEARCH.md, secao 6.1):
o savestate e tirado DEPOIS da ultima execucao do VU1, entao a memoria de dados ja contem o
pacote que o PCSX2 gerou (HIPOTESE: o mesmo que o XGKICK enviou ao GS). Reexecutar o
microprograma sobre esse estado e comparar o que ele ESCREVE com o que ja estava la e um teste de
fidelidade da aritmetica e da decodificacao, nao uma prova de que o GS recebeu esses bytes. Para
nao contar valores herdados, cada entrada roda duas vezes: normal e com as palavras que a primeira
execucao escreveu "envenenadas" (0xA5A5A5A5) antes da segunda.

Nada e escrito em `local-data/`. A saida e deterministica (sem datas nem tempos).
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import p2s_reader as p2s  # noqa: E402
import vu1_blockb as blockb  # noqa: E402
import vu1_interp as vu  # noqa: E402
import vu_isa as isa  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
POISON = 0xA5A5A5A5
MAX_STEPS = 30000
MIN_WORDS = 8  # minimo de palavras escritas para uma entrada poder ser a "melhor"

COLUMNS = ("savestate", "entrada_pc", "terminou", "erro", "pares", "ciclos", "xgkick", "fechados",
           "palavras_pacote", "escritas", "iguais_escritas", "iguais_escritas_envenenado",
           "stall_ciclos", "leitura_flag_pendente", "leitura_q_pendente", "vi_anterior_desvio")


def entry_pcs(micro):
    """Entradas da tabela de despacho: posicoes iniciais (2 instrucoes) cujo inferior e `B`."""
    return [2 * k for k in range(40) if isa.decode_lower(micro[2 * k][0]).name == "B"]


def block_b_match(micro, uploads):
    """(instrucoes iguais, total) do bloco B contra a micromemoria do savestate."""
    total = equal = 0
    for address, chunk in uploads:
        for offset, pair in enumerate(chunk):
            total += 1
            equal += micro[address + offset] == pair
    return equal, total


def _words(blob, first_word, count):
    return [struct.unpack_from("<I", blob, 4 * ((first_word + i) % (vu.DATA_QWORDS * 4)))[0] for i in range(count)]


def _compare(result, original):
    """(palavras, escritas, iguais entre as escritas) somando os pacotes fechados."""
    words = written = equal = 0
    for kick in result.xgkicks:
        if not kick.closed:
            continue
        count = len(kick.data) // 4
        saved = _words(original, kick.address * 4, count)
        produced = struct.unpack(f"<{count}I", kick.data)
        words += count
        for i in range(count):
            if kick.written[i]:
                written += 1
                equal += produced[i] == saved[i]
    return words, written, equal


def run_entry(micro, state, entry_pc, poison_words=None):
    memory = bytearray(state["data"])
    for word in poison_words or ():
        struct.pack_into("<I", memory, 4 * word, POISON)
    machine = vu.VU1(micro, bytes(memory), state["vf"], state["vi"], state["acc"],
                     top=state["top"], itop=state["itop"])
    return machine, machine.run(entry_pc, max_steps=MAX_STEPS)


def evaluate_entry(micro, state, entry_pc):
    machine, result = run_entry(micro, state, entry_pc)
    words, written, equal = _compare(result, state["data"])
    machine2, result2 = run_entry(micro, state, entry_pc, machine.written)
    _w2, written2, equal2 = _compare(result2, state["data"])
    hazards = result.hazards
    return {"entrada_pc": entry_pc, "terminou": int(result.finished), "erro": result.error.split(":")[0],
            "pares": result.steps, "ciclos": result.cycles, "xgkick": len(result.xgkicks),
            "fechados": sum(1 for k in result.xgkicks if k.closed), "palavras_pacote": words,
            "escritas": written, "iguais_escritas": equal,
            "iguais_escritas_envenenado": equal2 if written2 == written else -1,
            "stall_ciclos": hazards["stall_ciclos"], "leitura_flag_pendente": hazards["leitura_flag_pendente"],
            "leitura_q_pendente": hazards["leitura_q_pendente"],
            "vi_anterior_desvio": hazards["vi_escrito_pelo_anterior_lido_por_desvio"]}


def load_state(path):
    save = p2s.Savestate(path)
    regs, vif1 = save.vu1_regs(), save.vif1_regs()
    return {"save": save, "micro": p2s.vu1_instructions(save.vu1_micro()), "data": save.vu1_data(),
            "vf": regs["vf"], "vi": regs["vi"], "acc": regs["acc"], "top": vif1["TOP"], "itop": vif1["ITOP"],
            "vif1": vif1}


def best_entry(rows):
    """Regra explicita: entre as entradas com >= MIN_WORDS palavras escritas, a de maior fracao de
    palavras iguais (versao envenenada); empate: mais palavras escritas; empate: menor pc."""
    candidates = [r for r in rows if r["escritas"] >= MIN_WORDS and r["iguais_escritas_envenenado"] >= 0]
    if not candidates:
        return None
    return max(candidates, key=lambda r: (r["iguais_escritas_envenenado"] / r["escritas"], r["escritas"], -r["entrada_pc"]))


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--savestates", type=Path, required=True, help="diretorio com os .p2s")
    parser.add_argument("--elf", type=Path, required=True, help="ELF de referencia (somente leitura)")
    parser.add_argument("--tsv", type=Path, help="grava a tabela completa (sem bytes do jogo)")
    parser.add_argument("--variantes", action="store_true",
                        help="mede, nas melhores entradas, as variantes de arredondamento e de interlock")
    args = parser.parse_args(argv)
    try:
        uploads = blockb.load_block_b(args.elf)
        files = sorted(args.savestates.glob("*.p2s"))
        if not files:
            raise p2s.P2sError(f"nenhum .p2s em {args.savestates}")
        table, summary = [], []
        for path in files:
            state = load_state(path)
            equal, total = block_b_match(state["micro"], uploads)
            rows = [evaluate_entry(state["micro"], state, pc) for pc in entry_pcs(state["micro"])]
            for row in rows:
                table.append((path.name, row))
            best = best_entry(rows)
            summary.append((path.name, equal, total, state["vif1"], best, rows))
    except (p2s.P2sError, blockb.BlockBError, OSError) as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    if args.tsv:
        lines = ["\t".join(COLUMNS)]
        for name, row in table:
            lines.append("\t".join([name] + [str(row[c]) for c in COLUMNS[1:]]))
        args.tsv.parent.mkdir(parents=True, exist_ok=True)
        args.tsv.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    for name, equal, total, vif1, best, rows in summary:
        text = "nenhuma entrada com palavras escritas suficientes" if best is None else (
            f"melhor entrada pc={best['entrada_pc']}: {best['iguais_escritas_envenenado']}/{best['escritas']} "
            f"palavras escritas iguais (pacote de {best['palavras_pacote']} palavras)")
        print(f"{name}: bloco B {equal}/{total}; TOP={vif1['TOP']:#x} ITOP={vif1['ITOP']:#x}; {text}")
    if args.variantes:
        print_variants(files, summary)
    return 0


VARIANTS = (("adotada: chop + interlock", {}),
            ("arredondar ao mais proximo", {"round_nearest": True}),
            ("MADD fundido (um arredondamento)", {"fused_madd": True}),
            ("sem interlock de VF/ACC", {"interlock": False}))


def print_variants(files, summary):
    """Antes/depois: iguais/escritas da melhor entrada de cada savestate sob cada variante."""
    saved = {k: getattr(vu.Options, k) for k in ("round_nearest", "fused_madd", "interlock")}
    try:
        for label, change in VARIANTS:
            for key, value in saved.items():
                setattr(vu.Options, key, change.get(key, value))
            cells = []
            for path, (name, _e, _t, _v, best, _rows) in zip(files, summary):
                if best is None:
                    continue
                row = evaluate_entry(*_state_args(path), best["entrada_pc"])
                cells.append(f"{name[-7:-4]}:{row['iguais_escritas']}/{row['escritas']}")
            print(f"variante {label}: " + " ".join(cells))
    finally:
        for key, value in saved.items():
            setattr(vu.Options, key, value)


def _state_args(path):
    state = load_state(path)
    return state["micro"], state


if __name__ == "__main__":
    sys.exit(main())
