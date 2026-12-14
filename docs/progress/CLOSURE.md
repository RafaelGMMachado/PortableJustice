# Fechamento por subsistema

Gerado por `python decomp/tools/closure.py`; não edite à mão. Raízes em [`roots.tsv`](roots.tsv).
Um subsistema pode começar a ser portado quando a árvore de chamadas dele chegar a 100% em C.

## Definições

- **Alcançáveis**: funções a partir das raízes por arestas diretas (`jal`/`j` para início de função) e indiretas (endereço de função tomado no código, ou ponteiro de função em dados referidos pela função, seguindo ponteiros entre blocos de dados). Tabelas de salto (`jtbl_`) são internas.
- **Só indiretas**: não alcançadas só com arestas diretas. As indiretas são uma aproximação por excesso (a tabela inteira conta, mesmo que só uma entrada seja usada). `jalr` com ponteiro que não aparece como símbolo no código nem nos dados (montado em execução) não gera aresta.
- **Substituídas**: origem cxx_runtime, libc, middleware, sdk; o port troca por outra coisa. Ficam fora dos totais e a busca não desce nelas. Origem `unknown` conta como código a decompilar.
- **Bytes desbloqueados**: bytes em asm da subárvore exclusiva da função (árvore de dominadores): ela mesma mais o que só se alcança passando por ela. Converter a função não converte essa subárvore; o número mede quanto do fechamento depende dela. Em `blockers.tsv` vale o maior valor entre as raízes.
- Percentuais arredondados para baixo.

## Resumo

| Raiz | Funções | Bytes | % C (funções) | % C (bytes) | Diretas (% C bytes) | Só indiretas (funções / bytes) | Substituídas (funções / bytes) |
|---|---:|---:|---:|---:|---:|---:|---:|
| entrada | 6318 | 1801552 | 63.8 | 24.9 | 1280 (25.9) | 5038 / 1439388 | 178 / 46996 |
| frontend | 2825 | 765684 | 63.7 | 30.1 | 713 (29.0) | 2112 / 589216 | 128 / 39416 |
| carga_de_fase | 3636 | 1017576 | 63.1 | 28.1 | 1028 (30.4) | 2608 / 748328 | 127 / 34868 |
| personagem | 3419 | 947472 | 63.9 | 29.3 | 668 (39.4) | 2751 / 743184 | 119 / 33912 |
| camera | 443 | 97976 | 75.6 | 41.5 | 135 (32.3) | 308 / 61220 | 43 / 10836 |
| render | 2870 | 810912 | 63.2 | 29.3 | 488 (33.7) | 2382 / 662932 | 118 / 33764 |
| objetos | 35 | 7568 | 100.0 | 100.0 | 34 (100.0) | 1 / 76 | 2 / 2708 |
| particulas | 2808 | 774368 | 63.6 | 29.8 | 302 (30.2) | 2506 / 700768 | 117 / 33512 |
| hud | 2831 | 769964 | 63.7 | 30.0 | 430 (28.9) | 2401 / 673516 | 122 / 34236 |
| agua | 4 | 2080 | 75.0 | 66.3 | 4 (66.3) | 0 / 0 | 0 / 0 |
| script | 35 | 3436 | 100.0 | 100.0 | 12 (100.0) | 23 / 2020 | 4 / 224 |
| sincronia | 3499 | 978164 | 63.5 | 28.9 | 940 (28.7) | 2559 / 730480 | 119 / 33912 |
| audio | 2810 | 764012 | 63.6 | 30.3 | 323 (32.9) | 2487 / 691300 | 122 / 34656 |
| save | 2792 | 755848 | 63.8 | 30.4 | 658 (29.7) | 2134 / 592744 | 117 / 33512 |

## entrada

- `FUN_00117e68`: Inicialização principal, chamada pelo ponto de entrada. Evidência: _start (sdk, 0x0031BFB8) chama FUN_00117e68; referencia "preMainLoop %dk %dk" e "f:/jla/src/game/core.cpp"
- `FUN_001171a8`: Laço principal do jogo (hipótese). Evidência: chamado só por FUN_00117e68; referencia "preLevelStart", "to level %s", "gameMiscSync" e "flashPlayerRun"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00117e68` | 1064 | 537632 |
| `FUN_001c0d30` | 3984 | 118464 |
| `FUN_001171a8` | 3224 | 108024 |
| `FUN_002947c8` | 1792 | 85384 |
| `FUN_002eab80` | 2096 | 35564 |
| `FUN_002eb4c8` | 956 | 32028 |
| `FUN_00147768` | 1292 | 30400 |
| `FUN_00334b58` | 1216 | 30372 |
| `FUN_001154c0` | 1092 | 26176 |
| `FUN_002cc930` | 1124 | 25992 |
| `FUN_002f33d0` | 864 | 24216 |
| `FUN_00160d58` | 3588 | 23028 |
| `FUN_001c2160` | 2620 | 22632 |
| `FUN_002cd0b8` | 2020 | 21224 |
| `FUN_002c4c18` | 1172 | 21132 |
| `FUN_002f9d90` | 932 | 21060 |
| `FUN_00304f58` | 788 | 19704 |
| `FUN_00313130` | 1216 | 18172 |
| `FUN_00309d68` | 792 | 16976 |
| `FUN_002e5e70` | 1096 | 15360 |

## frontend

- `FUN_0032f908`: Preparação do frontend e dos menus SWF (hipótese). Evidência: referencia "frontend.swb", "char_sel.swb", "pause.swb" e "Before Front End"; chamado por FUN_001752c0
- `FUN_0032fcb8`: Carga das telas de frontend, seleção de personagem e créditos (hipótese; origem unknown). Evidência: referencia "frontend.lmp", "frontend.swb", "char_sel.swb", "credits.lmp"
- `FUN_0014fa38`: Estado de abertura do frontend (hipótese). Evidência: referencia "frontbik.lmp"; chama FUN_0032fcb8; sem chamador por jal
- `FUN_00335578`: Despacho de comandos das telas de menu (hipótese). Evidência: chama FUN_00335898 (strings "GAME_DATA", "numPlayers") e FUN_00338800 (strings "APPLY_OPTIONS", "BUY_ITEM", "CHAR_VIEW")

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_002947c8` | 1792 | 96048 |
| `FUN_00279340` | 716 | 49992 |
| `FUN_002561a0` | 848 | 34472 |
| `FUN_0010f230` | 1832 | 23500 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15896 |
| `FUN_001e5140` | 1828 | 12828 |
| `FUN_003194b8` | 772 | 11004 |
| `FUN_00334b58` | 1216 | 9448 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_0014fa38` | 776 | 7576 |
| `FUN_00339ff0` | 3944 | 6768 |
| `FUN_001e17c0` | 732 | 5952 |
| `FUN_00279678` | 808 | 5796 |
| `FUN_00338800` | 4924 | 5612 |
| `FUN_0019a470` | 1616 | 5604 |
| `FUN_0015bbd8` | 2548 | 5416 |
| `FUN_00149bb8` | 748 | 5328 |

## carga_de_fase

- `FUN_001154c0`: Início de um novo mundo, chamado pelo laço principal. Evidência: referencia ";Core start new world"; chama FUN_00160d58 e FUN_001c0d30
- `FUN_00160d58`: Carga dos dados da fase. Evidência: referencia "Load World %s", "Level loaded %s" e "f:/jla/src/game/game.cpp"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_001154c0` | 1092 | 147504 |
| `FUN_001c0d30` | 3984 | 143812 |
| `FUN_002947c8` | 1792 | 94968 |
| `FUN_00160d58` | 3588 | 57508 |
| `FUN_00334b58` | 1216 | 37928 |
| `FUN_001c2160` | 2620 | 23104 |
| `FUN_0029edd8` | 4692 | 15328 |
| `FUN_00279340` | 716 | 13764 |
| `FUN_001d1a48` | 708 | 13304 |
| `FUN_00339ff0` | 3944 | 11848 |
| `FUN_001e5140` | 1828 | 11128 |
| `FUN_00160488` | 1040 | 9604 |
| `FUN_001da500` | 5960 | 8996 |
| `FUN_001dde98` | 4384 | 8924 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_001d6b20` | 2764 | 6876 |
| `FUN_001168a0` | 1452 | 6704 |
| `FUN_001dc9d8` | 2704 | 6416 |
| `FUN_001e17c0` | 732 | 5952 |

## personagem

- `FUN_001c0d30`: Criação e inicialização do jogador (a atualização por quadro está em FUN_001c2160, abaixo). Evidência: referencia "Create player @ %f,%f,%f" e "Done player init for player %d"
- `FUN_001c2160`: Atualização do herói por quadro (mapeamento 2026-12-08 [C]; o caminho a partir de runObjects é hipótese). Evidência: lê e grava ator+0x784/+0x78C (ação), chama FUN_001cd440 e FUN_001c3b88 (que chama FUN_001c4690, o dano)
- `FUN_0012e6d8`: Regeneração de vida e energia do herói [C]. Evidência: não regenera energia na ação 0x11 (ator+0x784); usa Player+0x0C/+0x44 de D_006C2D60
- `FUN_001c4c88`: Soma pontos na barra de super (limite 100) [C]. Evidência: limita Player+0x06 a 100 e liga ator+0x3CC no máximo

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_001c0d30` | 3984 | 115128 |
| `FUN_002947c8` | 1792 | 94968 |
| `FUN_00279340` | 716 | 50220 |
| `FUN_00334b58` | 1216 | 48960 |
| `FUN_002561a0` | 848 | 37304 |
| `FUN_001c2160` | 2620 | 23104 |
| `FUN_00339ff0` | 3944 | 21696 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15328 |
| `FUN_003194b8` | 772 | 13988 |
| `FUN_001d1a48` | 708 | 13304 |
| `FUN_001e5140` | 1828 | 11128 |
| `FUN_001da500` | 5960 | 8996 |
| `FUN_001dde98` | 4384 | 8924 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_001d6b20` | 2764 | 6876 |
| `FUN_001dc9d8` | 2704 | 6416 |
| `FUN_001e17c0` | 732 | 5952 |

## camera

- `FUN_0015f5f8`: Tarefa por quadro "camera" (prio 11) [C]. Evidência: registrada por FUN_00148240 com o nome "camera"; chama FUN_001099e0 se *(u32*)0x3FABF8 != 0 e *(s8*)0x3F7D52 == 0
- `FUN_001099e0`: Atualização da câmera; a chamada no laço principal (0x117530) é de PREPARAÇÃO, num laço contado, não por quadro. Evidência: chamada por FUN_0015f5f8 (tarefa por quadro) e, no laço principal, em 0x117530 só na preparação; referencia ">>>  CAMERA FIRST TIME  <<<"; chama FUN_0010b060 -> FUN_0010c830 ("Camera Info: Failed to obtain target")
- `FUN_00109ca8`: Troca do modo de câmera. Evidência: referencia "set camera mode to %d"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_001a84e8` | 3384 | 12072 |
| `FUN_0010b060` | 1448 | 7788 |
| `FUN_0015bbd8` | 2548 | 5672 |
| `FUN_0010b890` | 1148 | 2368 |
| `FUN_001bbe20` | 640 | 2336 |
| `FUN_0010e608` | 852 | 2148 |
| `FUN_003230d0` | 556 | 1980 |
| `FUN_0010a8f8` | 1892 | 1892 |
| `FUN_0010c830` | 1836 | 1836 |
| `FUN_0015e1e0` | 652 | 1556 |
| `FUN_0010c150` | 1404 | 1404 |
| `FUN_0010d370` | 1300 | 1300 |
| `FUN_001b0ac8` | 820 | 1236 |
| `FUN_00166b68` | 1220 | 1220 |
| `FUN_001b8028` | 1212 | 1212 |
| `FUN_0017c390` | 180 | 1088 |
| `FUN_001a92b8` | 1060 | 1060 |
| `FUN_0015b568` | 1032 | 1032 |
| `FUN_0010bd10` | 1008 | 1008 |
| `FUN_001a8080` | 980 | 980 |

## render

- `FUN_00162070`: Desenho do mundo e do automapa pelo jogo (hipótese). Evidência: chamado só pelo laço principal; marcadores "gameDrawWorld" e "gameDrawAutoMap"
- `FUN_00160430`: Tarefa por quadro "gameDrawWorld" (prio 30) [C]. Evidência: registrada por FUN_00148240 com o nome "gameDrawWorld"
- `FUN_00160408`: Tarefa por quadro "gameDrawAutoMap" (prio 29) [C]. Evidência: registrada por FUN_00148240 com o nome "gameDrawAutoMap"
- `FUN_0014be00`: Tarefa por quadro "drawFloorSprites" (prio 28) [C]. Evidência: registrada por FUN_00148240 com o nome "drawFloorSprites"
- `FUN_00172488`: Tarefa por quadro "transformSceneLight" (prio 12) [C]. Evidência: registrada por FUN_00148240 com o nome "transformSceneLight"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_002947c8` | 1792 | 96048 |
| `FUN_00334b58` | 1216 | 72628 |
| `FUN_00279340` | 716 | 47492 |
| `FUN_002561a0` | 848 | 31972 |
| `FUN_0010f230` | 1832 | 23500 |
| `FUN_00339ff0` | 3944 | 21584 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_00162070` | 612 | 18964 |
| `FUN_001bb878` | 1360 | 16820 |
| `FUN_0029edd8` | 4692 | 15896 |
| `FUN_001ba550` | 3356 | 15460 |
| `FUN_003194b8` | 772 | 13876 |
| `FUN_001e5140` | 1828 | 12828 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_0010b060` | 1448 | 7788 |
| `FUN_001e17c0` | 732 | 5952 |
| `FUN_00279678` | 808 | 5796 |
| `FUN_00338800` | 4924 | 5612 |

## objetos

- `FUN_00183a58`: Tarefa por quadro "runObjects" (prio 10): atualização dos objetos e atores [C]. Evidência: registrada por FUN_00148240 com o nome "runObjects"
- `func_001831D8`: Tarefa por quadro "drawObjects" (prio 21) [C]. Evidência: registrada por FUN_00148240 com o nome "drawObjects"
- `FUN_00160310`: Tarefa por quadro "gameSetObjectVis" (prio 0) [C]. Evidência: registrada por FUN_00148240 com o nome "gameSetObjectVis"

Nada em asm: o fechamento está todo em C.

## particulas

- `FUN_0018bf70`: Tarefa por quadro "updateParticles" (prio 15) [C]. Evidência: registrada por FUN_00148240 com o nome "updateParticles"
- `FUN_0018a9f8`: Tarefa por quadro "drawParticles" (prio 65) [C]. Evidência: registrada por FUN_00148240 com o nome "drawParticles"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00190418` | 3612 | 542096 |
| `FUN_00334b58` | 1216 | 431096 |
| `FUN_002947c8` | 1792 | 96048 |
| `FUN_00279340` | 716 | 52936 |
| `FUN_002561a0` | 848 | 37416 |
| `FUN_0010f230` | 1832 | 23500 |
| `FUN_00339ff0` | 3944 | 21696 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15896 |
| `FUN_003194b8` | 772 | 13988 |
| `FUN_001e5140` | 1828 | 12828 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_001e17c0` | 732 | 5952 |
| `FUN_00279678` | 808 | 5796 |
| `FUN_00338800` | 4924 | 5612 |
| `FUN_0019a470` | 1616 | 5604 |
| `FUN_0015bbd8` | 2548 | 5416 |
| `FUN_00149bb8` | 748 | 5328 |

## hud

- `func_001694A0`: Tarefa por quadro "HUD Run" (prio 50) [C]. Evidência: registrada por FUN_00148240 com o nome "HUD Run"
- `FUN_001694f0`: Tarefa por quadro "HUD Draw" (prio 51) [C]. Evidência: registrada por FUN_00148240 com o nome "HUD Draw"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00334b58` | 1216 | 408160 |
| `FUN_002947c8` | 1792 | 96048 |
| `FUN_00279340` | 716 | 51108 |
| `FUN_002561a0` | 848 | 35588 |
| `FUN_0010f230` | 1832 | 23500 |
| `FUN_00339ff0` | 3944 | 21696 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15896 |
| `FUN_003194b8` | 772 | 13988 |
| `FUN_001e5140` | 1828 | 12828 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_001e17c0` | 732 | 5952 |
| `FUN_00279678` | 808 | 5796 |
| `FUN_00338800` | 4924 | 5612 |
| `FUN_0019a470` | 1616 | 5604 |
| `FUN_0015bbd8` | 2548 | 5416 |
| `FUN_00149bb8` | 748 | 5328 |
| `FUN_001a6068` | 1796 | 5296 |

## agua

- `FUN_001bb850`: Tarefa por quadro "runwater" (prio 0) [C]. Evidência: registrada por FUN_00148240 com o nome "runwater"

1 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00100000` | 700 | 700 |

## script

- `FUN_00171f18`: Tarefa por quadro "Script" (prio 125) [C]. Evidência: registrada por FUN_00148240 com o nome "Script"

Nada em asm: o fechamento está todo em C.

## sincronia

- `FUN_0015ec98`: Tarefa por quadro "gameMiscSync" (prio 1) [C]. Evidência: registrada por FUN_00148240 com o nome "gameMiscSync"; o nome também aparece no laço principal FUN_001171a8

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00149230` | 1664 | 166428 |
| `FUN_001c0d30` | 3984 | 143840 |
| `FUN_002947c8` | 1792 | 94968 |
| `FUN_00334b58` | 1216 | 46884 |
| `FUN_00279340` | 716 | 34772 |
| `FUN_001c2160` | 2620 | 23104 |
| `FUN_002561a0` | 848 | 21856 |
| `FUN_00339ff0` | 3944 | 21696 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15328 |
| `FUN_003194b8` | 772 | 13988 |
| `FUN_001d1a48` | 708 | 13304 |
| `FUN_001e5140` | 1828 | 11128 |
| `FUN_001da500` | 5960 | 8996 |
| `FUN_001dde98` | 4384 | 8924 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_0010b060` | 1448 | 7788 |
| `FUN_001d6b20` | 2764 | 6876 |

## audio

- `FUN_001a2cc8`: Inicialização do som do jogo. Evidência: referencia "Sound Init..." e "Error Initialising sound"
- `FUN_001a2690`: Atualização do som por quadro (hipótese). Evidência: chamado por FUN_001171a8 e FUN_00160d58; chama FUN_001a0cd8 ("soundFlushCommandBuffer(): Failed to transfer to IOP")
- `FUN_001a3750`: Tocar um som pelo nome. Evidência: referencia ">>>>  Playing sound '%s'" e "soundPlaySound() rejected"

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00334b58` | 1216 | 421716 |
| `FUN_002947c8` | 1792 | 96048 |
| `FUN_00279340` | 716 | 52752 |
| `FUN_002561a0` | 848 | 37232 |
| `FUN_0010f230` | 1832 | 23500 |
| `FUN_00339ff0` | 3944 | 21264 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15896 |
| `FUN_003194b8` | 772 | 13988 |
| `FUN_001e5140` | 1828 | 12828 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_001e17c0` | 732 | 5952 |
| `FUN_00279678` | 808 | 5796 |
| `FUN_00338800` | 4924 | 5612 |
| `FUN_0019a470` | 1616 | 5604 |
| `FUN_0015bbd8` | 2548 | 5416 |
| `FUN_00149bb8` | 748 | 5328 |
| `FUN_001a6068` | 1796 | 5296 |

## save

- `FUN_0031cf28`: Serviço de comandos do memory card (save e load). Evidência: referencia "BASLUS-21304", "slot%d.bin", "MU_LOADSUMMARY", "muSaveNew"
- `FUN_0019b298`: Tarefa de criação do save (hipótese). Evidência: referencia "Save Task: Create Save Game"; sem chamador por jal

20 funções em asm que mais bytes bloqueiam:

| Função | Tamanho | Bytes desbloqueados |
|---|---:|---:|
| `FUN_00334b58` | 1216 | 418996 |
| `FUN_002947c8` | 1792 | 96048 |
| `FUN_00279340` | 716 | 49688 |
| `FUN_002561a0` | 848 | 34168 |
| `FUN_0010f230` | 1832 | 23500 |
| `FUN_00339ff0` | 3944 | 21696 |
| `FUN_001c0750` | 1500 | 20152 |
| `FUN_0029edd8` | 4692 | 15896 |
| `FUN_003194b8` | 772 | 13988 |
| `FUN_001e5140` | 1828 | 12828 |
| `FUN_001df960` | 1344 | 8472 |
| `FUN_00319dd0` | 532 | 8468 |
| `FUN_001a84e8` | 3384 | 7880 |
| `FUN_001e17c0` | 732 | 5952 |
| `FUN_00279678` | 808 | 5796 |
| `FUN_00338800` | 4924 | 5612 |
| `FUN_0019a470` | 1616 | 5604 |
| `FUN_0015bbd8` | 2548 | 5416 |
| `FUN_00149bb8` | 748 | 5328 |
| `FUN_001a6068` | 1796 | 5296 |
