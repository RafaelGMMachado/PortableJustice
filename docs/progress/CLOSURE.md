# Fechamento por subsistema

Gerado por `python decomp/tools/closure.py`; não edite à mão. Raízes em [`roots.tsv`](roots.tsv).
Um subsistema pode começar a ser portado quando a árvore de chamadas dele chegar a 100% em C.

## Definições

- **Alcançáveis**: funções a partir das raízes por arestas diretas (`jal`/`j` para início de função) e indiretas (endereço de função tomado no código, ou ponteiro de função em dados referidos pela função, seguindo ponteiros entre blocos de dados). Tabelas de salto (`jtbl_`) são internas.
- **Só indiretas**: não alcançadas só com arestas diretas. As indiretas são uma aproximação por excesso (a tabela inteira conta, mesmo que só uma entrada seja usada). `jalr` com ponteiro que não aparece como símbolo no código nem nos dados (montado em execução) não gera aresta.
- **Substituídas**: origem cxx_runtime, libc, middleware, port, sdk; o port troca por outra coisa. Ficam fora dos totais e a busca não desce nelas. `port` são as fronteiras de [`replaced.tsv`](replaced.tsv). Origem `unknown` conta como código a decompilar.
- **Bytes desbloqueados**: bytes em asm da subárvore exclusiva da função (árvore de dominadores): ela mesma mais o que só se alcança passando por ela. Converter a função não converte essa subárvore; o número mede quanto do fechamento depende dela. Em `blockers.tsv` vale o maior valor entre as raízes.
- Percentuais arredondados para baixo.

## Fronteiras do port

O port reescreve estas funções e o que só elas usam; papel e evidência de cada uma em [`replaced.tsv`](replaced.tsv).

| Sistema | Funções de entrada | Delas em asm |
|---|---:|---:|
| save | 5 | 0 |
| audio | 10 | 0 |
| video | 9 | 0 |
| controle | 4 | 0 |
| leitura | 6 | 0 |
| alocador | 23 | 0 |
| amx | 8 | 0 |
| quadro | 23 | 2 |
| agua | 1 | 1 |

## Resumo

| Raiz | Funções | Bytes | % C (funções) | % C (bytes) | Diretas (% C bytes) | Só indiretas (funções / bytes) | Substituídas (funções / bytes) |
|---|---:|---:|---:|---:|---:|---:|---:|
| entrada | 6136 | 1748024 | 100.0 | 100.0 | 1116 (100.0) | 5020 / 1441264 | 194 / 53236 |
| frontend | 2652 | 718436 | 100.0 | 100.0 | 548 (100.0) | 2104 / 588412 | 117 / 30788 |
| carga_de_fase | 3489 | 974500 | 100.0 | 100.0 | 888 (100.0) | 2601 / 752780 | 150 / 39552 |
| personagem | 3253 | 903584 | 100.0 | 100.0 | 432 (100.0) | 2821 / 748596 | 113 / 29540 |
| camera | 393 | 90080 | 100.0 | 100.0 | 105 (100.0) | 288 / 57432 | 57 / 12824 |
| render | 2705 | 767136 | 100.0 | 100.0 | 210 (100.0) | 2495 / 686088 | 114 / 29496 |
| objetos | 25 | 6388 | 100.0 | 100.0 | 24 (100.0) | 1 / 76 | 3 / 2896 |
| particulas | 32 | 21496 | 100.0 | 100.0 | 32 (100.0) | 0 / 0 | 3 / 636 |
| hud | 487 | 103896 | 100.0 | 100.0 | 155 (100.0) | 332 / 65684 | 60 / 15948 |
| agua | 3 | 1380 | 100.0 | 100.0 | 3 (100.0) | 0 / 0 | 1 / 700 |
| script | 25 | 2256 | 100.0 | 100.0 | 12 (100.0) | 13 / 840 | 5 / 412 |
| sincronia | 3336 | 934516 | 100.0 | 100.0 | 787 (100.0) | 2549 / 729536 | 116 / 29860 |
| audio | 40 | 16336 | 100.0 | 100.0 | 40 (100.0) | 0 / 0 | 25 / 8272 |
| save | 2626 | 711960 | 100.0 | 100.0 | 495 (100.0) | 2131 / 592136 | 111 / 29140 |

## entrada

- `FUN_00117e68`: Inicialização principal, chamada pelo ponto de entrada. Evidência: _start (sdk, 0x0031BFB8) chama FUN_00117e68; referencia "preMainLoop %dk %dk" e "f:/jla/src/game/core.cpp"
- `FUN_001171a8`: Laço principal do jogo (hipótese). Evidência: chamado só por FUN_00117e68; referencia "preLevelStart", "to level %s", "gameMiscSync" e "flashPlayerRun"

Nada em asm: o fechamento está todo em C.

## frontend

- `FUN_0032f908`: Preparação do frontend e dos menus SWF (hipótese). Evidência: referencia "frontend.swb", "char_sel.swb", "pause.swb" e "Before Front End"; chamado por FUN_001752c0
- `FUN_0032fcb8`: Carga das telas de frontend, seleção de personagem e créditos (hipótese; origem unknown). Evidência: referencia "frontend.lmp", "frontend.swb", "char_sel.swb", "credits.lmp"
- `FUN_0014fa38`: Estado de abertura do frontend (hipótese). Evidência: referencia "frontbik.lmp"; chama FUN_0032fcb8; sem chamador por jal
- `FUN_00335578`: Despacho de comandos das telas de menu (hipótese). Evidência: chama FUN_00335898 (strings "GAME_DATA", "numPlayers") e FUN_00338800 (strings "APPLY_OPTIONS", "BUY_ITEM", "CHAR_VIEW")

Nada em asm: o fechamento está todo em C.

## carga_de_fase

- `FUN_001154c0`: Início de um novo mundo, chamado pelo laço principal. Evidência: referencia ";Core start new world"; chama FUN_00160d58 e FUN_001c0d30
- `FUN_00160d58`: Carga dos dados da fase. Evidência: referencia "Load World %s", "Level loaded %s" e "f:/jla/src/game/game.cpp"

Nada em asm: o fechamento está todo em C.

## personagem

- `FUN_001c0d30`: Criação e inicialização do jogador (a atualização por quadro está em FUN_001c2160, abaixo). Evidência: referencia "Create player @ %f,%f,%f" e "Done player init for player %d"
- `FUN_001c2160`: Atualização do herói por quadro (mapeamento 2026-12-08 [C]; o caminho a partir de runObjects é hipótese). Evidência: lê e grava ator+0x784/+0x78C (ação), chama FUN_001cd440 e FUN_001c3b88 (que chama FUN_001c4690, o dano)
- `FUN_0012e6d8`: Regeneração de vida e energia do herói [C]. Evidência: não regenera energia na ação 0x11 (ator+0x784); usa Player+0x0C/+0x44 de D_006C2D60
- `FUN_001c4c88`: Soma pontos na barra de super (limite 100) [C]. Evidência: limita Player+0x06 a 100 e liga ator+0x3CC no máximo

Nada em asm: o fechamento está todo em C.

## camera

- `FUN_0015f5f8`: Tarefa por quadro "camera" (prio 11) [C]. Evidência: registrada por FUN_00148240 com o nome "camera"; chama FUN_001099e0 se *(u32*)0x3FABF8 != 0 e *(s8*)0x3F7D52 == 0
- `FUN_001099e0`: Atualização da câmera; a chamada no laço principal (0x117530) é de PREPARAÇÃO, num laço contado, não por quadro. Evidência: chamada por FUN_0015f5f8 (tarefa por quadro) e, no laço principal, em 0x117530 só na preparação; referencia ">>>  CAMERA FIRST TIME  <<<"; chama FUN_0010b060 -> FUN_0010c830 ("Camera Info: Failed to obtain target")
- `FUN_00109ca8`: Troca do modo de câmera. Evidência: referencia "set camera mode to %d"

Nada em asm: o fechamento está todo em C.

## render

- `FUN_00162070`: Desenho do mundo e do automapa pelo jogo (hipótese). Evidência: chamado só pelo laço principal; marcadores "gameDrawWorld" e "gameDrawAutoMap"
- `FUN_00160430`: Tarefa por quadro "gameDrawWorld" (prio 30) [C]. Evidência: registrada por FUN_00148240 com o nome "gameDrawWorld"
- `FUN_00160408`: Tarefa por quadro "gameDrawAutoMap" (prio 29) [C]. Evidência: registrada por FUN_00148240 com o nome "gameDrawAutoMap"
- `FUN_0014be00`: Tarefa por quadro "drawFloorSprites" (prio 28) [C]. Evidência: registrada por FUN_00148240 com o nome "drawFloorSprites"
- `FUN_00172488`: Tarefa por quadro "transformSceneLight" (prio 12) [C]. Evidência: registrada por FUN_00148240 com o nome "transformSceneLight"

Nada em asm: o fechamento está todo em C.

## objetos

- `FUN_00183a58`: Tarefa por quadro "runObjects" (prio 10): atualização dos objetos e atores [C]. Evidência: registrada por FUN_00148240 com o nome "runObjects"
- `func_001831D8`: Tarefa por quadro "drawObjects" (prio 21) [C]. Evidência: registrada por FUN_00148240 com o nome "drawObjects"
- `FUN_00160310`: Tarefa por quadro "gameSetObjectVis" (prio 0) [C]. Evidência: registrada por FUN_00148240 com o nome "gameSetObjectVis"

Nada em asm: o fechamento está todo em C.

## particulas

- `FUN_0018bf70`: Tarefa por quadro "updateParticles" (prio 15) [C]. Evidência: registrada por FUN_00148240 com o nome "updateParticles"
- `FUN_0018a9f8`: Tarefa por quadro "drawParticles" (prio 65) [C]. Evidência: registrada por FUN_00148240 com o nome "drawParticles"

Nada em asm: o fechamento está todo em C.

## hud

- `func_001694A0`: Tarefa por quadro "HUD Run" (prio 50) [C]. Evidência: registrada por FUN_00148240 com o nome "HUD Run"
- `FUN_001694f0`: Tarefa por quadro "HUD Draw" (prio 51) [C]. Evidência: registrada por FUN_00148240 com o nome "HUD Draw"

Nada em asm: o fechamento está todo em C.

## agua

- `FUN_001bb850`: Tarefa por quadro "runwater" (prio 0) [C]. Evidência: registrada por FUN_00148240 com o nome "runwater"

Nada em asm: o fechamento está todo em C.

## script

- `FUN_00171f18`: Tarefa por quadro "Script" (prio 125) [C]. Evidência: registrada por FUN_00148240 com o nome "Script"

Nada em asm: o fechamento está todo em C.

## sincronia

- `FUN_0015ec98`: Tarefa por quadro "gameMiscSync" (prio 1) [C]. Evidência: registrada por FUN_00148240 com o nome "gameMiscSync"; o nome também aparece no laço principal FUN_001171a8

Nada em asm: o fechamento está todo em C.

## audio

- `FUN_001a2cc8`: Inicialização do som do jogo. Evidência: referencia "Sound Init..." e "Error Initialising sound"
- `FUN_001a2690`: Atualização do som por quadro (hipótese). Evidência: chamado por FUN_001171a8 e FUN_00160d58; chama FUN_001a0cd8 ("soundFlushCommandBuffer(): Failed to transfer to IOP")
- `FUN_001a3750`: Tocar um som pelo nome. Evidência: referencia ">>>>  Playing sound '%s'" e "soundPlaySound() rejected"

Nada em asm: o fechamento está todo em C.

## save

- `FUN_0031cf28`: Serviço de comandos do memory card (save e load). Evidência: referencia "BASLUS-21304", "slot%d.bin", "MU_LOADSUMMARY", "muSaveNew"
- `FUN_0019b298`: Tarefa de criação do save (hipótese). Evidência: referencia "Save Task: Create Save Game"; sem chamador por jal

Nada em asm: o fechamento está todo em C.
