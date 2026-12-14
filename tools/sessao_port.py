#!/usr/bin/env python3
"""Grava uma sessao de jogo no PCSX2 para analise: memoria dos herois, RAM, video e GS dumps.

Uso: abra o jogo no PCSX2 (PINE ligado), rode  python tools/sessao_port.py  e jogue.
Salve GS dumps com Shift+F8 quando quiser. Ctrl+C no terminal encerra.

Cada sessao vai para local-data/sessoes/<data_hora>/:
  quadros.bin   amostras ~60/s: dois jogadores e atores, quem esta no controle, ultimo inimigo atingido e chefe
  estado.bin    ficha dos herois, progresso, inventario e fase, gravados so quando mudam (layout em formato.json)
  eventos.log   o que mudou (vida, energia, super, controle, alvo, XP, inventario, fase), RAM e GS dumps, com horario
  ram/          RAM inteira (gzip) no comeco, a cada --ram-a-cada segundos e no fim
  gs/           copia do que aparecer na pasta snaps durante a sessao (os originais ficam la)
  video.mp4     gravacao da tela inteira (--sem-video desliga)

So le o emulador; nunca escreve na memoria.
"""
import argparse
import glob
import gzip
import json
import os
import shutil
import signal
import socket
import struct
import subprocess
import sys
import threading
import time

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SNAPS = os.path.join(os.environ.get("APPDATA", ""), "emudeck", "Emulators", "PCSX2-Qt", "snaps")

RAM_TAM = 0x2000000
JOGADORES, JOGADORES_TAM = 0x6C2D60, 0x170       # esquerda em +0x00, direita em +0xB8
PONTEIROS = (0x6C2DCC, 0x6C2E84)                 # ator do heroi (esquerda, direita)
ATOR_TAM = 0x800
CABECALHO = struct.Struct("<dII")                # time.time(), ator esquerdo, ator direito
CONTROLE = 0x3FB1C8                              # u8 direita, u8 esquerda (1 = controlado)
ALVOS = (0x3FAD40, 0x3FBB98)                     # -> no; [no+0xC] = ator (ultimo atingido, chefe da barra fixa)
ALVO_TAM = 0x500
EXTRA = struct.Struct("<BB6xII")                 # controle dir, controle esq, ator alvo, ator chefe

HEROIS, N_HEROIS, HEROI_TAM = 0x3A5CE0, 15, 0x78
ESTADO = (("herois", HEROIS, N_HEROIS * HEROI_TAM), ("progresso", 0x3A5440, 0x40),
          ("inventario", 0x575DD0, 33 * 4), ("n_itens", 0x3FAD8C, 4), ("fase", 0x5ADD48, 8),
          ("dificuldade", 0x3F7604, 4), ("cargas", 0x3F6F50, 4))


def valido(p, tam):
    return 0x100000 <= p <= RAM_TAM - tam


def u32(b, desloc=0):
    return struct.unpack_from("<I", b, desloc)[0]


def texto(b):
    return b.split(b"\0")[0].decode("ascii", "replace")


def ler_alvos(pine):
    """Atores do inimigo atingido e do chefe: (ponteiros, blocos)."""
    nos = [u32(b) for b in pine.blocos([(a, 4) for a in ALVOS])]
    atores = [0, 0]
    com_no = [i for i, n in enumerate(nos) if valido(n, 0x10)]
    if com_no:
        for i, b in zip(com_no, pine.blocos([(nos[i] + 0xC, 4) for i in com_no])):
            atores[i] = u32(b) if valido(u32(b), ALVO_TAM) else 0
    com_ator = [i for i, a in enumerate(atores) if a]
    lidos = pine.blocos([(atores[i], ALVO_TAM) for i in com_ator]) if com_ator else []
    blocos = [bytes(ALVO_TAM)] * 2
    for i, b in zip(com_ator, lidos):
        blocos[i] = b
    return atores, blocos


def mudancas_estado(antes, agora):
    """Linhas legiveis do que mudou entre duas leituras de ESTADO."""
    linhas = []
    for i in range(N_HEROIS):
        a, b = (x["herois"][i * HEROI_TAM:(i + 1) * HEROI_TAM] for x in (antes, agora))
        if a == b:
            continue
        for nome, desloc, fmt in (("nivel", 3, "<B"), ("pontos", 4, "<B"), ("xp total", 0x10, "<f")):
            va, vb = struct.unpack_from(fmt, a, desloc)[0], struct.unpack_from(fmt, b, desloc)[0]
            if va != vb:
                linhas.append(f"heroi {i} {nome} {va:g} -> {vb:g}")
        for n in range(9):
            ini = 0x14 + 0x0B * n
            if a[ini:ini + 11] != b[ini:ini + 11]:
                linhas.append(f"heroi {i} poder {n}: rank/boosts {a[ini:ini + 11].hex()} -> {b[ini:ini + 11].hex()}")
    if antes["inventario"] != agora["inventario"] or antes["n_itens"] != agora["n_itens"]:
        linhas.append(f"inventario mudou ({u32(agora['n_itens'])} itens)")
    if antes["progresso"] != agora["progresso"]:
        linhas.append("progresso da historia mudou")
    if antes["fase"] != agora["fase"]:
        linhas.append(f"fase {texto(antes['fase'])!r} -> {texto(agora['fase'])!r}")
    for nome in ("dificuldade", "cargas"):
        if antes[nome] != agora[nome]:
            linhas.append(f"{nome} {u32(antes[nome])} -> {u32(agora[nome])}")
    return linhas


class Pine:
    READ64, GAME_ID, STATUS = 3, 0x0C, 0x0F

    def __init__(self):
        # 28012 = hub que deixa varios programas lerem juntos; 28011 = PCSX2 direto
        for porta in (28012, 28011):
            try:
                self.sock = socket.create_connection(("127.0.0.1", porta), timeout=2)
                break
            except OSError:
                pass
        else:
            sys.exit("Nao conectou no PCSX2. Abra o jogo e confira se o PINE esta ligado.")
        self.sock.settimeout(10)
        self.sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)

    def _receber(self, n):
        buf = bytearray()
        while len(buf) < n:
            parte = self.sock.recv(min(n - len(buf), 1 << 20))
            if not parte:
                raise OSError("PCSX2 fechou a conexao")
            buf += parte
        return bytes(buf)

    def _trocar(self, comandos):
        self.sock.sendall(struct.pack("<I", len(comandos) + 4) + comandos)
        resposta = self._receber(struct.unpack("<I", self._receber(4))[0] - 4)
        if resposta[0] != 0:
            raise OSError("PCSX2 recusou o comando (ha um jogo carregado?)")
        return resposta[1:]

    def id_jogo(self):
        r = self._trocar(bytes([self.GAME_ID]))
        return r[4:].split(b"\0")[0].decode("ascii", "replace")

    def pausado(self):
        return struct.unpack("<I", self._trocar(bytes([self.STATUS]))[:4])[0] == 1

    def blocos(self, faixas):
        """Le varias faixas (endereco, tamanho) numa mensagem so."""
        cmd, cortes = bytearray(), []
        for ini, tam in faixas:
            base = ini & ~7
            n = (ini + tam - base + 7) // 8
            for i in range(n):
                cmd += struct.pack("<BI", self.READ64, base + 8 * i)
            cortes.append((ini - base, tam, n * 8))
        dados, pos, saida = self._trocar(bytes(cmd)), 0, []
        for desloc, tam, total in cortes:
            saida.append(dados[pos + desloc:pos + desloc + tam])
            pos += total
        return saida

    def ram(self):
        lote, saida = 50000 * 8, bytearray()
        for ini in range(0, RAM_TAM, lote):
            saida += self.blocos([(ini, min(lote, RAM_TAM - ini))])[0]
        return bytes(saida)


def achar_ffmpeg():
    base = os.path.join(os.environ.get("LOCALAPPDATA", ""), "Microsoft", "WinGet")
    achados = [shutil.which("ffmpeg")] + glob.glob(os.path.join(base, "Links", "ffmpeg.exe")) \
        + glob.glob(os.path.join(base, "Packages", "Gyan.FFmpeg*", "*", "bin", "ffmpeg.exe"))
    return next((a for a in achados if a), None)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--saida", default=os.path.join(RAIZ, "local-data", "sessoes"))
    ap.add_argument("--snaps", default=SNAPS, help="pasta snaps do PCSX2")
    ap.add_argument("--ram-a-cada", type=float, default=30, help="segundos; 0 = so no comeco e no fim")
    ap.add_argument("--sem-video", action="store_true")
    ap.add_argument("--duracao", type=float, help="encerra sozinho depois de N segundos")
    args = ap.parse_args()

    pine = Pine()
    try:
        jogo = pine.id_jogo()
    except OSError:
        sys.exit("O PCSX2 respondeu, mas nao ha jogo carregado. Abra o Justice League Heroes e rode de novo.")
    if jogo != "SLUS-21304":
        sys.exit(f"Jogo carregado: {jogo!r}. Os enderecos sao da versao SLUS-21304.")
    if not os.path.isdir(args.snaps):
        sys.exit(f"Pasta snaps nao encontrada: {args.snaps} (use --snaps)")

    destino = os.path.join(args.saida, time.strftime("%Y%m%d_%H%M%S"))
    for sub in ("ram", "gs"):
        os.makedirs(os.path.join(destino, sub))
    formato = {
        "quadros.bin": {
            "registro": CABECALHO.size + JOGADORES_TAM + 2 * ATOR_TAM + EXTRA.size + 2 * ALVO_TAM,
            "campos": ["f64 time.time()", "u32 ator esquerdo", "u32 ator direito",
                       f"jogadores {JOGADORES:#x} ({JOGADORES_TAM:#x} bytes)",
                       f"ator esquerdo ({ATOR_TAM:#x} bytes, zeros se ponteiro invalido)",
                       f"ator direito ({ATOR_TAM:#x} bytes)",
                       "u8 controle dir, u8 controle esq, 6 bytes vazios, u32 ator alvo, u32 ator chefe",
                       f"ator alvo ({ALVO_TAM:#x} bytes)", f"ator chefe ({ALVO_TAM:#x} bytes)"]},
        "estado.bin": {"campos": ["f64 time.time()"] + [f"{n} {a:#x} ({t} bytes)" for n, a, t in ESTADO]},
    }
    with open(os.path.join(destino, "formato.json"), "w", encoding="utf-8") as f:
        json.dump(formato, f, indent=2)

    log = open(os.path.join(destino, "eventos.log"), "w", encoding="utf-8")

    def registrar(texto, mostrar=True):
        t = time.time()
        linha = f"{time.strftime('%H:%M:%S', time.localtime(t))}.{int(t % 1 * 1000):03d}  {texto}"
        log.write(linha + "\n")
        log.flush()
        if mostrar:
            print(linha, flush=True)

    parar = threading.Event()   # Ctrl+C so marca: nao interrompe uma troca PINE pela metade
    signal.signal(signal.SIGINT, lambda *_: parar.set())

    ffmpeg = None
    if not args.sem_video:
        exe = achar_ffmpeg()
        if exe:
            ffmpeg = subprocess.Popen(
                [exe, "-hide_banner", "-loglevel", "error", "-y", "-f", "gdigrab", "-framerate", "30",
                 "-draw_mouse", "0", "-i", "desktop", "-c:v", "libx264", "-preset", "ultrafast", "-crf", "28",
                 "-pix_fmt", "yuv420p", "-vf", "pad=ceil(iw/2)*2:ceil(ih/2)*2",
                 os.path.join(destino, "video.mp4")],
                stdin=subprocess.PIPE, creationflags=getattr(subprocess, "CREATE_NEW_PROCESS_GROUP", 0))
            registrar("video: inicio da gravacao da tela")
        else:
            registrar("ffmpeg nao encontrado: sessao sem video")

    gravadores = []

    def copiar_ram():
        t0 = time.time()
        dados = pine.ram()
        nome = f"ram_{time.strftime('%H%M%S', time.localtime(t0))}.bin.gz"

        def gravar():
            with gzip.open(os.path.join(destino, "ram", nome), "wb", compresslevel=1) as f:
                f.write(dados)

        th = threading.Thread(target=gravar)
        th.start()
        gravadores.append(th)
        registrar(f"RAM copiada em {time.time() - t0:.2f} s -> {nome}")

    antigos = set(os.listdir(args.snaps))
    vistos, copiados = {}, set()

    def vigiar_snaps():
        """Copia o que for novo em snaps, depois que o tamanho parar de mudar."""
        for nome in set(os.listdir(args.snaps)) - antigos - copiados:
            origem = os.path.join(args.snaps, nome)
            tam = os.path.getsize(origem)
            if tam and vistos.get(nome) == tam:
                shutil.copy2(origem, os.path.join(destino, "gs", nome))
                copiados.add(nome)
                registrar(f"snaps: {nome}")
            vistos[nome] = tam

    quadros = open(os.path.join(destino, "quadros.bin"), "wb")
    estados = open(os.path.join(destino, "estado.bin"), "wb")
    estado = None
    print(f"Gravando em {destino}\nJogue. Shift+F8 salva um GS dump. Ctrl+C aqui encerra.\n", flush=True)

    inicio = proximo = time.time()
    fim_amostras = None
    proxima_ram, proximo_snaps, anterior, n, pausado = inicio, inicio, {}, 0, False
    proximo_estado, controle0, alvo0 = inicio, None, [None, None]
    try:
        while not parar.is_set():
            agora = time.time()
            if args.duracao and agora - inicio >= args.duracao:
                break
            if agora >= proximo_snaps:
                vigiar_snaps()
                proximo_snaps = agora + 1
                p = pine.pausado()
                if p != pausado:
                    pausado = p
                    registrar("jogo pausado" if p else "jogo retomado")
            if not pausado:
                if agora >= proxima_ram:
                    copiar_ram()
                    proxima_ram = time.time() + args.ram_a_cada if args.ram_a_cada else float("inf")
                ptrs = [struct.unpack("<I", b)[0] for b in pine.blocos([(a, 4) for a in PONTEIROS])]
                ok = [valido(p, ATOR_TAM) for p in ptrs]
                faixas = [(JOGADORES, JOGADORES_TAM)] + [(p, ATOR_TAM) for p, v in zip(ptrs, ok) if v]
                lidos = pine.blocos(faixas)
                jogadores, resto = lidos[0], lidos[1:]
                atores = [resto.pop(0) if v else bytes(ATOR_TAM) for v in ok]
                ctrl = pine.blocos([(CONTROLE, 2)])[0]
                alvos, blocos_alvo = ler_alvos(pine)
                quadros.write(CABECALHO.pack(time.time(), *ptrs) + jogadores + atores[0] + atores[1]
                              + EXTRA.pack(ctrl[0], ctrl[1], *alvos) + blocos_alvo[0] + blocos_alvo[1])
                n += 1
                for lado, base, ator, tem_ator in zip(("esq", "dir"), (0, 0xB8), atores, ok):
                    vida = struct.unpack_from("<f", jogadores, base + 0x0C)[0]
                    energia = struct.unpack_from("<f", jogadores, base + 0x44)[0]
                    acao = struct.unpack_from("<I", ator, 0x784)[0] if tem_ator else None
                    barra = jogadores[base + 6]
                    v0, e0, a0, s0 = anterior.get(lado, (vida, energia, acao, barra))
                    if abs(vida - v0) >= 0.5:
                        registrar(f"{lado} vida {v0:.1f} -> {vida:.1f}")
                    if e0 - energia >= 5:      # so gasto; a regeneracao fica no quadros.bin
                        registrar(f"{lado} energia {e0:.1f} -> {energia:.1f}")
                    if acao != a0:
                        poder = struct.unpack_from("<i", ator, 0x708)[0] if tem_ator and acao == 0x11 else None
                        registrar(f"{lado} acao {a0} -> {acao}" + (f" (poder {poder})" if poder is not None else ""),
                                  mostrar=False)
                    if barra != s0:
                        registrar(f"{lado} super {s0} -> {barra}", mostrar=False)
                    anterior[lado] = (vida, energia, acao, barra)
                if ctrl != controle0:
                    registrar(f"controle: esq={ctrl[1]} dir={ctrl[0]}")
                    controle0 = ctrl
                for i, (nome, ator_alvo, bloco) in enumerate(zip(("alvo", "chefe"), alvos, blocos_alvo)):
                    if ator_alvo != alvo0[i]:
                        if ator_alvo:
                            p = u32(bloco, 0x2C)
                            tipo = texto(pine.blocos([(p, 32)])[0]) if valido(p, 32) else "?"
                            registrar(f"{nome} {ator_alvo:#x} {tipo} classe {u32(bloco):#x} "
                                      f"+0x444={struct.unpack_from('<f', bloco, 0x444)[0]:.1f}")
                        elif alvo0[i]:
                            registrar(f"{nome} sumiu", mostrar=False)
                        alvo0[i] = ator_alvo
                if time.time() >= proximo_estado:
                    proximo_estado = time.time() + 0.25
                    lidos = pine.blocos([(a, t) for _, a, t in ESTADO])
                    novo = {nome: b for (nome, _, _), b in zip(ESTADO, lidos)}
                    if novo != estado:
                        estados.write(struct.pack("<d", time.time()) + b"".join(lidos))
                        for linha in mudancas_estado(estado, novo) if estado else []:
                            registrar(linha)
                        estado = novo
            proximo = max(proximo + 1 / 60, time.time())
            time.sleep(proximo - time.time() if proximo > time.time() else 0)
        fim_amostras = time.time()
        if not pine.pausado() or n:
            copiar_ram()
    except OSError as e:
        registrar(f"conexao encerrada: {e}")
    finally:
        try:
            vigiar_snaps()
            time.sleep(1)
            vigiar_snaps()
        finally:
            if ffmpeg and ffmpeg.poll() is None:
                try:
                    ffmpeg.communicate(b"q", timeout=15)
                except subprocess.TimeoutExpired:
                    ffmpeg.kill()
            quadros.close()
            estados.close()
            for th in gravadores:
                th.join()
            dur = max((fim_amostras or time.time()) - inicio, 0.001)
            registrar(f"fim: {n} amostras em {dur:.0f} s ({n / dur:.0f}/s), {len(copiados)} arquivos de snaps")
            log.close()
            print(destino)


if __name__ == "__main__":
    main()
