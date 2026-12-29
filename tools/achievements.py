#!/usr/bin/env python3
"""A lista de conquistas do port.

    python tools/achievements.py --import PLANEJAMENTO.json    # refaz port/achievements/achievements.json a partir do planejamento do estúdio
    python tools/achievements.py                               # refaz os dois arquivos que saem dela

De achievements.json saem port/app/achievements_list.cpp, que vai no jogo, e recomplauncher.json, ao lado dela: a mesma lista no formato do Recomp
Achievements, para o site deles. Lá o que conta é o nome do evento. Quem libera cada uma é a função do jogo
ligada em port/app/achievement_hooks.cpp; "count" é quantas vezes, nas que somam de uma partida para outra. A regra de achievements.json, sobre a memória, serve para os testes conferirem esses avisos.

Os ícones estão em port/achievements/icons: um PNG quadrado por categoria (story.png...). Um com o nome do evento (first-response.png) vale só para
aquela conquista. O site pede 256 x 256 ou mais; no jogo saem com 64 x 64.
"""
import argparse
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HOME = ROOT / "port" / "achievements"
LIST, SITE, CODE = HOME / "achievements.json", HOME / "recomplauncher.json", ROOT / "port" / "app" / "achievements_list.cpp"
# A categoria do planejamento -> a daqui e o ícone que o site já tem.
CATEGORIES = {"1.": "story", "2.": "combat", "3.": "heroes", "Zerando": "shop", "4.": "boosts", "5.": "challenges"}
SITE_ICONS = {"story": "flag:blue", "combat": "swords:red", "heroes": "star:gold", "shop": "coins:green", "boosts": "gem:purple", "challenges": "target:orange"}
TYPES = {"progression": "progression", "win_condition": "win", "missable": "missable"}
POINTS = {5: 5, 10: 10, 15: 10, 20: 25, 25: 25, 50: 50}  # os do RetroAchievements -> os que o Recomp Achievements aceita


def slug(title):
    return re.sub(r"[^a-z0-9]+", "-", title.lower().replace("'", "")).strip("-")


def imported(plan):
    out = []
    for item in plan:
        if not item.get("logica"):
            continue
        category = next(name for start, name in CATEGORIES.items() if item["categoria"].startswith(start))
        entry = {"id": item["id"], "event": slug(item["titulo_en"]), "title": item["titulo_en"], "description": item["descricao_en"],
                 "points": POINTS[int(item["pontos"])], "category": category}
        if item["tipo"]:
            entry["type"] = TYPES[item["tipo"]]
        out.append({**entry, "rule": item["logica"]})
    # As da história na ordem em que acontecem.
    order = ("First Response", "A Hive of Trouble", "Signal Intercepted", "A Chill Down the Spine", "War on Mars", "Aftershock Averted", "Monkey Situation", "Clear Skies")
    place = {title: i for i, title in enumerate(order)}
    names = list(CATEGORIES.values())
    return sorted(out, key=lambda a: (names.index(a["category"]), place.get(a["title"], len(order))))


def site(achievements):
    keep = ("id", "title", "description", "points", "type", "event")
    return {"format": 1, "game": "justice-league-heroes", "source": "events", "console": "ps2",
            "achievements": [{**{key: a[key] for key in keep if key in a}, "icon": SITE_ICONS[a["category"]]} for a in achievements]}


def icon_of(entry):
    own = HOME / "icons" / f"{entry['event']}.png"
    return own if own.exists() else HOME / "icons" / f"{entry['category']}.png"


def pixels(path):
    """64 x 64 em 256 cores: a paleta (RGBA, com o alfa do GS, até 128) e os pontos."""
    from PIL import Image
    image = Image.open(path).convert("RGBA").resize((64, 64), Image.LANCZOS).quantize(256, method=Image.Quantize.FASTOCTREE)
    palette = list(image.getpalette("RGBA"))
    palette += [0] * (1024 - len(palette))
    palette[3::4] = [(a * 128 + 127) // 255 for a in palette[3::4]]
    return bytes(palette) + image.tobytes()


def text(value):
    return json.dumps(value, ensure_ascii=True)


def code(achievements):
    icons = sorted({icon_of(a) for a in achievements})
    lines = ["// Feito por tools/achievements.py a partir de port/achievements. Não editar.", '#include "achievements.hpp"', "", "namespace jlh::app {", "",
             "const Achievement kAchievements[] = {"]
    lines += [f"    {{{a['id']}, {text(a['event'])}, {text(a['title'])}, {text(a['description'])}, {a['points']}, {icons.index(icon_of(a))}, {a.get('count', 0)}}}," for a in achievements]
    lines += ["};", f"const int kAchievementCount = {len(achievements)};", "", f"const uint32_t kAchievementIcons[][1280] = {{"]
    for path in icons:
        data = pixels(path)
        words = [f"0x{int.from_bytes(data[i:i + 4], 'little'):x}" for i in range(0, len(data), 4)]
        lines += [f"    {{  // {path.stem}", *("        " + ", ".join(words[i:i + 16]) + "," for i in range(0, len(words), 16)), "    },"]
    return "\n".join([*lines, "};", "", "}  // namespace jlh::app", ""])


def outputs(achievements):
    return {SITE: json.dumps(site(achievements), indent=2, ensure_ascii=False) + "\n", CODE: code(achievements)}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--import", dest="plan", type=Path, metavar="PLANEJAMENTO")
    options = parser.parse_args()
    if options.plan:
        own = [a for a in json.loads(LIST.read_text(encoding="utf-8")) if "rule" not in a]  # as que só existem no port
        LIST.write_text(json.dumps(imported(json.loads(options.plan.read_text(encoding="utf-8"))) + own, indent=2, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
    achievements = json.loads(LIST.read_text(encoding="utf-8"))
    for path, content in outputs(achievements).items():
        path.write_text(content, encoding="utf-8", newline="\n")
    print(f"{len(achievements)} conquistas, {sum(a['points'] for a in achievements)} pontos")
