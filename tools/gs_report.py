#!/usr/bin/env python3
"""Replay every GS dump of one or more folders and write a local "port x PCSX2" HTML page.

For each dump: the replayed frame chosen by tools/gs_compare.py next to the screenshot embedded in
the dump, the difference, the percentage of every VSync and what was discarded or unsupported. The
page holds game images: keep it under local-data/ (the default).
"""
from __future__ import annotations

import argparse
import html
import json
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_port  # noqa: E402
import gs_compare  # noqa: E402
import gs_image  # noqa: E402
import gs_menu  # noqa: E402
import gs_replay  # noqa: E402
import gsdump  # noqa: E402

DEFAULT_OUT = build_port.ROOT / "local-data" / "build" / "gs-report"

STYLE = """
body{font:14px system-ui,sans-serif;margin:24px;background:#15171a;color:#ddd}
table{border-collapse:collapse;margin:8px 0}td,th{border:1px solid #444;padding:3px 8px;text-align:left}
a{color:#8bf}figure{display:inline-block;margin:0 8px 8px 0;vertical-align:top}img{width:480px;max-width:100%}
h2{margin-top:32px;border-top:1px solid #444;padding-top:16px}.used{background:#263a2a}.error{color:#f88}
"""


def default_folders() -> list[Path]:
    """local-data/gs-dumps and local-data/sessoes of this tree, or else of $ORQ_MAIN_REPO."""
    roots = [build_port.ROOT]
    if os.environ.get("ORQ_MAIN_REPO"):
        roots.append(Path(os.environ["ORQ_MAIN_REPO"]))
    for root in roots:
        found = [d for d in (root / "local-data" / "gs-dumps", root / "local-data" / "sessoes") if d.is_dir()]
        if found:
            return found
    return []


def find_dumps(folders) -> list[Path]:
    found = []
    for folder in map(Path, folders):
        found += sorted([*folder.rglob("*.gs.xz"), *folder.rglob("*.gs")])
    return found


def run_one(exe, dump: Path, out: Path, name: str, extra=()) -> dict:
    """Writes <out>/<name>/{port,pcsx2,diferenca,mascara}.png and returns what the page shows. For a dump of
    a known menu the result also keeps `_dados` (port picture, capture, pixel classes) in memory, for the
    comparison between instants; generate() removes it before anything is written."""
    folder = out / name
    folder.mkdir(parents=True, exist_ok=True)
    result = {"nome": name, "dump": str(dump)}
    try:
        report = gs_replay.replay_and_compare(exe, dump, folder / "ultimo.ppm", folder / "vsync", extra=extra)
        width, height, expected = gs_compare.reference(dump)
        used = report["comparacao"]["usado"]
        details = report["quadros_detalhe"]
        frames = [gs_image.read_ppm(folder / f"vsync{k}.ppm")[2] for k in range(len(details))]
        initial = gs_image.read_ppm(folder / "vsyncinicial.ppm")[2]
        image = frames[used]
        gs_image.write(folder / "port.png", width, height, image)
        gs_image.write(folder / "pcsx2.png", width, height, expected)
        gs_image.write(folder / "diferenca.png", width, height, gs_compare.compare(image, expected)[2])
        report["regioes"] = gs_compare.regions(image, expected, width)
        report["deslocamento"] = gs_compare.best_shift(image, expected, width)
        split = gs_menu.split_dump(exe, dump, len(details), extra=extra)
        classes = split.get("classes") or [gs_menu.no_video_classes(expected)] * len(details)
        report["separacao"] = {"video": split["video"],
                               **gs_menu.measure(frames, expected, classes, details, used, initial)}
        if split["video"]:
            gs_image.write(folder / "mascara.png", width, height, gs_compare.class_image(classes[used]))
        result["relatorio"] = report
        if gs_menu.menu_label(name):
            result["_dados"] = {"image": image, "expected": expected, "classes": classes[used]}
    except (OSError, ValueError, gsdump.DumpError, gs_replay.ReplayError) as error:
        result["erro"] = str(error)
    for leftover in folder.glob("*.ppm"):  # the page only needs the PNGs
        leftover.unlink()
    return result


def counts(values: dict) -> str:
    return "; ".join(f"{html.escape(k)}: {v}" for k, v in sorted(values.items())) or "nenhum"


def regions_text(report: dict) -> str:
    """"liso 68% do quadro: 83.8% · ...": share of the picture and ±8 percentage of each region class."""
    parts = []
    for name in gs_compare.REGION_NAMES:
        region = report["regioes"][name]
        value = "-" if region["porcentagem"] is None else f'{region["porcentagem"]:.1f}%'
        parts.append(f'{name} {region["parcela"]:.0f}% do quadro: {value}')
    return " · ".join(parts)


def shift_text(report: dict) -> str:
    shift = report["deslocamento"]
    return f'({shift["dx"]:+d}, {shift["dy"]:+d}): {shift["porcentagem"]:.3f}%'


def pct(entry) -> str:
    return "-" if not entry or entry["porcentagem"] is None else f'{entry["porcentagem"]:.1f}%'


def split_text(report: dict) -> str:
    """"jogo 7.6% do quadro: 80.0% · misto ... · vídeo ...", or the note that the dump has no video layer."""
    split = report.get("separacao")
    if not split or not split["video"]:
        return "sem vídeo detectado (tudo é jogo)"
    official = split["oficial"]
    return " · ".join(f'{name} {official[key]["parcela"]:.1f}% do quadro: {pct(official[key])}'
                      for key, name in (("jogo", "jogo"), ("misto", "misto"), ("video", "vídeo")))


def menu_order(results: list[dict]) -> list[dict]:
    """Known menu dumps first (grouped, by id), then every other dump in the order found."""
    def key(item):
        index, result = item
        label = gs_menu.menu_label(result["nome"])
        return (0, label[0], gs_menu.dump_id(result["nome"])) if label else (1, "", f"{index:06d}")
    return [result for _, result in sorted(enumerate(results), key=key)]


def percent(value) -> str:
    return "-" if value is None else f"{value:.1f}%"


def criterion_text(split: dict) -> str:
    """"passa (80.0 ≥ 82.0 − 2)" / "não passa (...)" for criterion A, or "-" without a verdict."""
    verdict = split.get("criterio_a") if split else None
    if not verdict:
        return "-"
    mark = "passa" if verdict["passa"] else "não passa"
    text = (f'{mark} ({verdict["port"]:.1f} {"≥" if verdict["passa"] else "<"} '
            f'{verdict["limite"]:.1f} − {verdict["margem"]:g})')
    game = verdict.get("so_jogo")
    if game:  # information only: the same test on the "jogo" class
        text += (f'; só jogo: {"passa" if game["passa"] else "não passa"} ({game["port"]:.1f} '
                 f'{"≥" if game["passa"] else "<"} {game["limite"]:.1f} − {verdict["margem"]:g})')
    return text


def menu_section(results: list[dict]) -> str:
    """Table of the menu dumps (label, total, game, mixed, video, outside the video, memory limit) and the
    variation between the instants of the same menu."""
    esc = html.escape
    rows, groups = [], {}
    for result in results:
        label = gs_menu.menu_label(result["nome"])
        if not label or "erro" in result:
            continue
        split = result["relatorio"]["separacao"]
        official, limit = split["oficial"], split["limite_memoria"]
        groups.setdefault(label[0], []).append(result)
        rows.append(f'<tr><td><a href="#{esc(result["nome"])}">{esc(gs_menu.dump_id(result["nome"]))}</a></td>'
                    f'<td>{esc(label[1])}</td><td>{pct(official["total"])}</td><td>{pct(official["jogo"])}</td>'
                    f'<td>{pct(official["misto"])}</td><td>{pct(official["video"])}</td>'
                    f'<td>{pct(official["fora_do_video"])}</td><td>{pct(limit["jogo"])} / {pct(limit["video"])}</td>'
                    f'<td>{pct(limit["fora_do_video"])}</td><td>{criterion_text(split)}</td></tr>')
    if not rows:
        return ""
    text = ('<h2 id="menus">Menus: jogo x vídeo</h2><p>Classes pelo próprio port (vídeo trocado por preto e por '
            'branco, tools/gs_menu.py); ±8 contra a captura. "limite da composição": a memória do PCSX2 no começo do '
            'dump, composta pelo port sem desenhar nada, contra a mesma captura (jogo / vídeo): o que a comparação dá '
            'sem nenhum desenho do port. Critério A (DECIDIDO em 2026-12-10, docs/port/GRAPHICS_MENU_CRITERIO.md): só '
            'vale a região fora do vídeo (jogo + misto); o vídeo é ignorado; passa quando "fora do vídeo" do port '
            '≥ o limite da mesma região − 2 pontos.</p><table><tr><th>dump</th><th>o que é</th><th>total</th>'
            '<th>só jogo</th><th>misto (UI translúcida)</th><th>só vídeo</th><th>fora do vídeo</th>'
            '<th>limite da composição</th><th>limite: fora do vídeo</th><th>critério A (menu)</th></tr>'
            + "".join(rows) + "</table>")
    for group, items in sorted(groups.items()):
        pairs = [(a, b) for i, a in enumerate(items) for b in items[i + 1:] if "_dados" in a and "_dados" in b]
        for first, second in pairs:
            result = gs_menu.instants(first["_dados"], second["_dados"])
            body = "".join(
                f'<tr><td>{name}</td><td>{entry["parcela"]:.1f}%</td><td>{percent(entry["captura"])}</td>'
                f'<td>{percent(entry["port"])}</td><td>{" / ".join(percent(v) for v in entry["port_vs_captura"])}</td></tr>'
                for name, entry in result.items())
            text += (f'<h3>{esc(group)}: {esc(gs_menu.dump_id(first["nome"]))} x {esc(gs_menu.dump_id(second["nome"]))}'
                     '</h3><table><tr><th>onde as duas mostram a mesma camada</th><th>parcela</th>'
                     '<th>captura x captura</th><th>port x port</th><th>port x captura (cada dump)</th></tr>'
                     + body + "</table>")
    return text


def vsync_table(report: dict) -> str:
    split = report["separacao"]
    if not split["video"]:
        return ""
    rows = "".join(f'<tr><td>VSync {v["vsync"]}</td><td>{v["campo"]}</td><td>{v["herdado"]:.1f}%</td>'
                   f'<td>{pct(v["total"])}</td><td>{pct(v.get("jogo"))}</td><td>{pct(v.get("misto"))}</td>'
                   f'<td>{pct(v.get("video"))}</td></tr>' for v in split["por_vsync"])
    return ('<table><tr><th>quadro</th><th>campo</th><th>herdado</th><th>total</th><th>jogo</th><th>misto</th>'
            f'<th>vídeo</th></tr>{rows}</table>')


def page(results: list[dict]) -> str:
    esc = html.escape
    rows, sections = [], []
    for result in menu_order(results):
        name = esc(result["nome"])
        if "erro" in result:
            rows.append(f'<tr><td><a href="#{name}">{name}</a></td><td class="error" colspan="9">falhou</td></tr>')
            sections.append(f'<h2 id="{name}">{name}</h2><p class="error">{esc(result["erro"])}</p>')
            continue
        report = result["relatorio"]
        evaluation = report["comparacao"]
        label = gs_menu.menu_label(result["nome"])
        rows.append(f'<tr><td><a href="#{name}">{name}</a></td><td>{esc(label[1]) if label else ""}</td>'
                    f'<td>{evaluation["porcentagem"]:.3f}%</td><td>{split_text(report)}</td>'
                    f'<td>{evaluation["usado"]}</td><td>{criterion_text(report["separacao"]) if label else ""}</td>'
                    f'<td>{regions_text(report)}</td><td>{shift_text(report)}</td>'
                    f'<td>{counts(report["nao_suportado"])}</td>'
                    f'<td>{counts(report["primitivas_descartadas"])}</td></tr>')
        frames = "".join(
            f'<tr{" class=used" if f["vsync"] == evaluation["usado"] else ""}><td>VSync {f["vsync"]}</td>'
            f'<td>{f["porcentagem"]:.3f}%</td><td>{f["herdado"]:.3f}%</td></tr>' for f in evaluation["quadros"])
        screenshot = Path(result["dump"].split(".gs")[0] + ".png")
        link = (f' · <a href="{esc(screenshot.resolve().as_uri())}">PNG do PCSX2 na resolução da janela</a>'
                if screenshot.is_file() else "")
        images = "".join(f'<figure><figcaption>{caption}</figcaption><a href="{name}/{file}.png">'
                         f'<img loading="lazy" src="{name}/{file}.png" alt="{caption}"></a></figure>'
                         for file, caption in (("port", f"port (VSync {evaluation['usado']})"),
                                               ("pcsx2", "PCSX2 (captura do dump)"), ("diferenca", "diferença"))
                                               + ((("mascara", "classes: jogo claro, misto amarelo, vídeo azul"),)
                                                  if report["separacao"]["video"] else ()))
        sections.append(
            f'<h2 id="{name}">{name}: {evaluation["porcentagem"]:.3f}%</h2><p>{esc(result["dump"])}{link}</p>'
            f'<div>{images}</div><p>Quadro usado: VSync {evaluation["usado"]}, {esc(evaluation["motivo"])}.</p>'
            f'<table><tr><th>quadro</th><th>±{evaluation["tolerancia"]}</th><th>herdado</th></tr>'
            f'<tr><td>começo (memória do PCSX2)</td><td>{evaluation["inicial"]["porcentagem"]:.3f}%</td><td>—</td></tr>'
            f'{frames}</table><p>Não suportado: {counts(report["nao_suportado"])}</p>'
            f'<p>Descartadas: {counts(report["primitivas_descartadas"])}</p>'
            f'<p>Jogo x vídeo no VSync usado: {split_text(report)}.</p>{vsync_table(report)}'
            f'<p>Regiões da referência (±{evaluation["tolerancia"]}): {regions_text(report)}.</p>'
            f'<p>Diagnóstico, fora da porcentagem oficial: com o port inteiro deslocado por (dx, dy) pixels de '
            f'saída, {shift_text(report)}.</p>')
    return ('<!doctype html>\n<html lang="pt-BR"><meta charset="utf-8"><title>port x PCSX2</title>'
            f'<style>{STYLE}</style><h1>port x PCSX2</h1>'
            '<p>A porcentagem é de pixels com R, G e B a até ±8 da captura embutida no dump. A captura é do começo '
            'do dump (o renderizador da gravação não é afirmado aqui: ver docs/port/GRAPHICS_MENU_CRITERIO.md).</p>'
            '<table><tr><th>dump</th><th>menu</th><th>±8</th><th>jogo / vídeo (parcela do quadro: ±8)</th><th>VSync</th><th>critério A (só menus)</th><th>regiões (parcela</th> do quadro: ±8 dentro dela)</th>'
            '<th>deslocamento global (diagnóstico)</th><th>não suportado</th><th>descartadas</th></tr>'
            + "".join(rows) + "</table>" + menu_section(results) + "".join(sections) + "</html>\n")


def generate(exe, dumps, out: Path, jobs: int = 4, extra=()) -> list[dict]:
    out.mkdir(parents=True, exist_ok=True)
    names, seen = [], {}
    for dump in dumps:
        name = dump.name.split(".gs")[0].replace(" ", "_")
        seen[name] = seen.get(name, 0) + 1
        names.append(name if seen[name] == 1 else f"{name}_{seen[name]}")
    with ThreadPoolExecutor(max(1, jobs)) as pool:
        results = list(pool.map(lambda pair: run_one(exe, pair[0], out, pair[1], extra), zip(dumps, names)))
    (out / "index.html").write_text(page(results), encoding="utf-8")
    plain = [{k: v for k, v in result.items() if k != "_dados"} for result in results]
    (out / "resumo.json").write_text(json.dumps(plain, indent=1, ensure_ascii=False) + "\n", encoding="utf-8")
    return results


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("folders", type=Path, nargs="*",
                        help="pastas com .gs/.gs.xz, vistas com as subpastas (padrão: gs-dumps e sessoes)")
    parser.add_argument("-o", "--output", type=Path, default=DEFAULT_OUT)
    parser.add_argument("--exe", type=Path, help="usa este gs_replay.exe em vez de compilar")
    parser.add_argument("--jobs", type=int, default=4, help="dumps ao mesmo tempo")
    parser.add_argument("--weave", action="store_true",
                        help="experimento: compõe os dois campos (gs_replay --weave); não é o padrão")
    args = parser.parse_args(argv)
    dumps = find_dumps(args.folders or default_folders())
    if not dumps:
        print("erro: nenhum dump encontrado", file=sys.stderr)
        return 1
    try:
        exe = args.exe or build_port.build()
    except build_port.BuildError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    results = generate(exe, dumps, args.output.resolve(), args.jobs, ["--weave"] if args.weave else [])
    for result in results:
        if "erro" in result:
            print(f"{result['nome']}: erro: {result['erro']}")
        else:
            report = result["relatorio"]
            evaluation = report["comparacao"]
            print(f"{result['nome']}: {evaluation['porcentagem']:.3f}% (VSync {evaluation['usado']}); "
                  f"deslocamento global {shift_text(report)}; jogo/vídeo: {split_text(report)}; "
                  f"não suportado: {json.dumps(report['nao_suportado'], ensure_ascii=False)}")
    print(f"página: {args.output.resolve() / 'index.html'}")
    return 1 if any("erro" in result for result in results) else 0


if __name__ == "__main__":
    sys.exit(main())
