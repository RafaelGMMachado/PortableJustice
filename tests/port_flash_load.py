"""Abrir (FUN_0032eee0) e soltar (FUN_0032f128 -> FUN_0032a900) um filme Flash, para test_port_flash."""
import struct
from pathlib import Path

import ee_interp
import port_flash_draw
import soft_doubles
from port_flash_frame import Endless, FRAMES, GLOBALS, GP, MOVIE, FrameRun, half
from port_flash_movies import word

OPEN, DROP, COMPLAINT = 0x0032EEE0, 0x0032F128, 0x00375A30
FRAME, OPEN_MOVIE, DROP_MOVIE, POINT = range(4)
# Livres num ELF recém-carregado: a lista de filmes, os textos e o conteúdo dos arquivos.
LIST, TEXT, LINKS, FILM = 0x01FC8000, 0x01FC8010, 0x01FC8800, 0x01000000
# As globais do leitor, o estado do rand e os vetores da triangulação, comparados como blocos.
READER = ((0x003B04A8, 4), (0x003FA118, 4), (0x003FA11C, 4), (0x003FA120, 4), (0x003FA124, 4), (0x003FA128, 4), (0x003FA130, 8), (0x003FA138, 8), (0x003FA1A4, 4),
          (0x006D3AD0, 0x800), (0x006D42D0, 0x800), (0x006D4AD0, 0x600), (0x006D50D0, 0x400))
DATA = Path(__file__).resolve().parents[1] / "local-data" / "extracted-run1" / "GAME" / "DATA"

# Os que juntos passam por tudo o que os filmes inventados alcançam (port_flash_files).
SEEDS = (0, 27, 71, 5, 55, 25, 100, 11, 2, 12, 34, 33, 22, 124, 17, 16, 4, 105, 36, 3, 103, 107, -2)
# O leitor, os objetos que ele cria e o que solta cada um. Ficam fora os métodos que nem abrir, nem soltar, nem o quadro chamam.
FUNCTIONS = """0017ca68 0017cb00 0017cc90 0017cff8 00326948 00326988 00326b70 00326be8 00326c60 00326cd8 00326dd8 00326e38 00326e90 00326fb0 00327408 003274f8 00327560
003275b8 00327600 00327660 00327928 00327948 00328220 00328230 003282c8 00328310 00328358 003283a8 00328470 00328548 00328610 00329670 003299c8 00329a78
00329ae8 00329af8 00329b18 00329b48 00329b78 00329bb0 00329be8 00329c20 00329d38 0032a4f0 0032a868 0032a900 0032a940 0032a9b0 0032aa70 0032ab40 0032acc8
0032aea8 0032aeb8 0032af18 0032afc0 0032afd0 0032afd8 0032b008 0032b140 0032b360 0032b418 0032b4a0 0032b4a8 0032b4b8 0032b4c0 0032b9e8 0032bef8 0032c030
0032c050 0032c070 0032c078 0032c080 0032c088 0032c090 0032c098 0032c190 0032c228 0032c368 0032c430 0032c5d0 0032ca40 0032cab0 0032ce70 0032d000 0032d410
0032da50 0032da58 0032dc08 0032e2d0 0032e2d8 0032e2e0 0032e300 0032e3c8 0032e4f0 0032e590 0032e5e8 0032e650 0032e720 0032e748 0032ead8 0032eee0 003305f0
003306e0 003307a8 00330a08 00330a78 00330e78 00330ee0 00330f28 00331098 003310f0 00331158 00331278 003315a8 003316c8 003317c8 00331be8 00335018 003352d0
003352e0 0033b638 0033b670 0033b7d0 0033b860 0033b8b8 0033b928 0033b9e8 0033ba88 0033bb28 0033bc00 0033bc60 0033bcd0 0033bd50 0033be58 0033bf60 0033bfa0
0033bfb0 0033c0a0 0033c108 0033c468 0033c4f0 0033cd50 0033ce60 0033cfb0 0033d008 0033d060 0033d188 0033d288 0033d2b8 0033d388 0033d3f8 0033d450 0033d8f8
0033da78 0033dcd0 0033dd48 0033dd60 0033ddf8 0033dea0 0033f5b8 0033f610 0033f618 0033f738 0033f748 0033f790 0033fde0 0033fdf0 00340080 003401a8 0039fc10
0039fcb8 0039fd00 0039fd08 0039fd10 0039fd88 0039fd90 0039fde0 0039fe68"""
CODE = port_flash_draw.ranges(FUNCTIONS + " 0032f160")
UNREACHABLE = (
    (0x0032F1D0, 0x0032F1D4),  # a mesma condição já foi vista logo antes
    # sem memória
    (0x00327628, 0x0032762C), (0x0032BF60, 0x0032BF7C), (0x0032C130, 0x0032C14C), (0x0032C648, 0x0032C660), (0x0032EFA4, 0x0032EFBC), (0x0032F034, 0x0032F048),
    (0x0033BCFC, 0x0033BD00), (0x0033BEA0, 0x0033BEA4), (0x0033C1EC, 0x0033C204), (0x0033C354, 0x0033C368), (0x0033CA30, 0x0033CA40),
    # o `break` de uma divisão por zero
    (0x0032DB98, 0x0032DB9C), (0x00330800, 0x00330804), (0x0033BCBC, 0x0033BCC0),
    # texto, tabela ou lista que o objeto já teria: o leitor chama cada uma só uma vez por objeto
    (0x00326B90, 0x00326BA4), (0x00326C08, 0x00326C1C), (0x00326C80, 0x00326C8C), (0x00326CF8, 0x00326D0C), (0x00331110, 0x00331124), (0x0033B8DC, 0x0033B8E0),
    (0x0033B8F4, 0x0033B908), (0x0033B968, 0x0033B980), (0x0033B988, 0x0033B99C), (0x0033DD8C, 0x0033DDBC), (0x0033DFA0, 0x0033DFC4), (0x0033E024, 0x0033E048),
    (0x0033E070, 0x0033E080), (0x0033E088, 0x0033E098), (0x0033E0A0, 0x0033E0C4), (0x0033E120, 0x0033E144),
    # destrutor chamado sem o pedido de devolver a memória, ou com ele num objeto que faz parte de outro
    (0x0017CB34, 0x0017CB40), (0x00326A0C, 0x00326A10), (0x0032858C, 0x00328598), (0x0033D2EC, 0x0033D2F0), (0x0033F770, 0x0033F77C), (0x0033FE18, 0x0033FE24),
    # campos que ninguém preenche: a proporção e a lista da forma em transição, o buffer do filme, a lista do sprite
    (0x0017CCB4, 0x0017CCDC), (0x00329C3C, 0x00329C40), (0x00329C4C, 0x00329C50), (0x00329C78, 0x00329C7C), (0x00329C9C, 0x00329D28), (0x0032A520, 0x0032A544),
    (0x0032A564, 0x0032A574), (0x0032A960, 0x0032A974),
    # o som sai sempre sem buffer de destino
    (0x0032DD00, 0x0032DD0C), (0x0032DDE8, 0x0032DDF0), (0x0032DE44, 0x0032DE50), (0x0032DF84, 0x0032DF90), (0x0032E000, 0x0032E00C), (0x0032E0D8, 0x0032E0E0),
    (0x0032E134, 0x0032E140), (0x0032E274, 0x0032E280),
    # ponteiro que acabou de ser usado
    (0x00331744, 0x00331748), (0x0032A98C, 0x0032A990), (0x0033D1B4, 0x0033D1B8),
    # a tabela de frases do jogo, sempre pronta
    (0x0033DF30, 0x0033DF40), (0x0033DF58, 0x0033DF68),
    # contorno sem caminho, caminho sem ponto e estado que o leitor não cria
    (0x0032B648, 0x0032B64C), (0x0032E3FC, 0x0032E404), (0x0033BE8C, 0x0033BE90), (0x0033C244, 0x0033C248), (0x0033C4C8, 0x0033C4CC), (0x0033C5A0, 0x0033C5A4),
    (0x0033C5AC, 0x0033C5B0), (0x0033C5C0, 0x0033C5C4), (0x0033C5F8, 0x0033C5FC),
    # número com o bit 63 ligado; script que passa do fim do arquivo
    (0x0032CE00, 0x0032CE14), (0x0032CFD8, 0x0032CFDC),
    # os caminhos de linha já saíram na FUN_0033c108
    (0x0033CAA0, 0x0033CAC0), (0x0033CAC8, 0x0033CAE8),
    # só um filme do disco (STA_WW) sai da memória com um sprite animado; test_disc_films exige
    (0x00331768, 0x00331780),
)
ANIMATED = range(0x00331768, 0x00331780, 4)


def missing(elf, code):
    """As instruções de abrir e soltar que não rodaram, fora os `nop` de alinhamento."""
    return port_flash_draw.missing(elf, code, CODE, UNREACHABLE)


def complain(*_):
    """Contornos que se cruzam: a triangulação avisa que uma tabela dela acabou e segue com lixo. O port para."""
    raise Endless


def disc_movies():
    """Os filmes do disco, sem os repetidos, do maior para o menor: nome e conteúdo."""
    found = {}
    for path in sorted(DATA.glob("*.LMP*")) if DATA.is_dir() else ():
        with path.open("rb") as file:
            head = file.read(0x88)
            if head[0x80:0x83] != b"FWS":
                continue
            file.seek(0x80)
            found.setdefault(file.read(struct.unpack_from("<I", head, 0x84)[0]), path.name.split(".")[0])
    return sorted(((name, data) for data, name in found.items()), key=lambda film: -len(film[1]))


class LoadRun(FrameRun):
    limit = 80_000_000
    known = (*GLOBALS, (0x003FC098, 0x18), (0x006D56D0, 0x37000))  # mais as tabelas da triangulação, que no port são outras

    def __init__(self, films, ram=None):
        """`films`: (nome, conteúdo)."""
        ram = ram or ee_interp.load_elf()
        struct.pack_into("<I", ram, MOVIE, LIST)
        struct.pack_into("<I", ram, FRAMES, 1234)  # o relógio do filme sai daqui
        self.at, self.films, self.texts = TEXT, {}, {}
        super().__init__(ram)
        if not word(ram, LIST):
            self.add(LIST, 4, (0,))
        at = FILM
        for name, data in films:
            ram[at:at + len(data)] = data
            self.add(at, len(data))
            self.films[name], at = at, at + len(data) + 0x1F & ~0xF
        for block in READER:
            self.add(*block)
        self.add(LINKS, 0x20, (0, 0xC, 0x10, 0x1C))

    def string(self, text):
        if text not in self.texts:
            data = text.encode("latin-1") + b"\0"
            self.ram[self.at:self.at + len(data)] = data
            self.texts[text] = self.at
            self.at += len(data) + 3 & ~3
        return self.texts[text]

    def finish_texts(self):
        self.add(TEXT, self.at - TEXT)

    def open(self, name, level="_level0"):
        return OPEN_MOVIE, self.string(name + ".swf"), self.films.get(name, 0), self.string(level)

    def drop(self, level="_level0"):
        return DROP_MOVIE, self.string(level), 0, 0

    def sprites_of(self, level=0):
        """O filme que está na posição `level` da lista e os sprites que ele define."""
        ram, node = self.ram, word(self.ram, LIST)
        for _ in range(level):
            node = node and word(ram, node + 0x48)
        if not node:  # um script sem fim impediu a abertura
            return []
        song = word(ram, node)
        found, item = [word(ram, song + 8)], word(ram, song)
        while item:
            if word(ram, word(ram, item)) == 3:
                found.append(word(ram, word(ram, item) + 0x30))
            item = word(ram, item + 4)
        return [(sprite, half(ram, sprite + 0x54)) for sprite in found]

    def story(self, rng, name="x"):
        """Uma vida inteira: abrir em três níveis, fora de ordem, rodar quadros, abrir por cima de um nível ocupado e soltar."""
        levels = [self.open(name, f"_level{i}") for i in range(5)]
        name_at = self.string("filho")
        drops = [self.drop(f"_level{i}") for i in range(5)]
        broken = [self.open(other) for other in self.films if other != name] + [self.open("falta")]

        def calls():
            yield from (levels[0], levels[3], levels[1])
            for level in (1, 0, 1):
                if not (sprites := self.sprites_of(level)):
                    continue
                for sprite, count in [sprites[0], *(rng.choice(sprites) for _ in range(2))]:
                    yield FRAME, sprite, rng.randrange(max(1, count)), 1
            yield from (levels[1], levels[2], drops[4], drops[3], levels[4])
            if self.sprites_of(1):
                yield from self.owned(name_at)
            yield from (drops[1], drops[4])
            yield from ((FRAME, sprite, max(1, count) - 1, 1) for sprite, count in self.sprites_of(1)[:2])
            yield from (drops[2], drops[0], *broken)

        return calls()

    def owned(self, name):
        """O que só outras partes do jogo dão a um sprite: filhos criados por fora, um nome e um filme carregado dentro dele."""
        first, *others = [sprite for sprite, _ in self.sprites_of(1)]
        node = word(self.ram, LIST)
        while word(self.ram, node + 0x48):
            node = word(self.ram, node + 0x48)
        for i, child in enumerate(others[:2]):
            yield POINT, LINKS + 0x10 * i, child, 1
            yield POINT, first + 0x88 if not i else LINKS + 0xC, LINKS + 0x10 * i, 1
        yield POINT, first + 0xC0, name, 1
        if others and word(self.ram, node + 0x44) == 4:  # o filme do nível 4 passa a ser do sprite
            yield POINT, others[0] + 0x90, word(self.ram, node), 1
            yield POINT, node, 0, 1

    def start(self, machine, call):
        kind, a, b, c = call
        if kind == POINT:
            struct.pack_into("<I", self.ram, a, b)
            return 0
        soft_doubles.install(machine)
        machine.hooks[COMPLAINT] = complain
        if kind == OPEN_MOVIE:
            try:
                return machine.call(OPEN, LIST, a, b, c, gp=GP)
            except AssertionError as error:  # contornos que se cruzam também fazem a triangulação sair das tabelas dela
                if "acesso inválido" in str(error):
                    raise Endless from None
                raise
        if kind == DROP_MOVIE:
            machine.call(DROP, LIST, a, gp=GP)
            return 0
        return super().start(machine, call[1:])

    @staticmethod
    def pokes(call):
        return ()

    @staticmethod
    def calls_text(calls):
        return " ".join(map(str, ["", len(calls), *(v for call in calls for v in call)]))
