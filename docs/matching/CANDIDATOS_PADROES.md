# Candidatos a casar com os padrões da FUN_0018b7e0 (09/12/2026)

Varredura de `docs/matching/near/` com `diff_function.py` (flag fixada) em 140 dos 153 arquivos; os outros 13 não compilam sozinhos (falta contexto no `.c`).
**72 dos 140 já batem** (estão em `decomp/src/functions.tsv` e fora de `skipped.tsv`): os arquivos de `near/` são resíduo e podem ser apagados. Sobram **68** (reduzidas abaixo) com diferença real, abaixo por faixa. Marca `[manual]` = existe arquivo em `local-data/manual`.
Padrões P1–P7: seção "Padrões da FUN_0018b7e0" em `docs/CODEGEN_MAP.md`.

## Faixa A: Troca de registrador, sem float, até 3 palavras (16)

P5: dar mais uma referência à variável trocada ou reaproveitá-la como temporária (prioridade `floor_log2(refs)*refs/vida`); não reordene o C. Se envolver global, P1. A família `FUN_001aa6a8/aa6d0/aa720/aa800` tem o mesmo formato: o que casar uma deve valer nas outras.

| função | dif/total | tipos | etiquetas | skipped | |
|---|---|---|---|---|---|
| FUN_001cd490 ✔ 0 dif. com P8, em local-data/manual | 2/7 | reg:1, reg_imm:1 | - | registrador |  |
| FUN_001aa6a8 | 2/10 | reg:2 | - | codegen |  |
| FUN_001aa720 | 2/11 | reg:2 | - | codegen | [manual] |
| FUN_001c0230 | 2/17 | reg:2 | - | registrador |  |
| FUN_00189298 | 2/32 | reg:2 | - | registrador |  |
| FUN_001aea70 | 3/25 | reg_imm:2, reg:1 | virtual | registrador |  |

## Faixa B: Troca de registrador com float ou com mais de 3 palavras (3)

P5 com o permuter de reaproveitar variável; P4 (escalares antes do `if`) quando houver vários campos float lidos do mesmo objeto.

| função | dif/total | tipos | etiquetas | skipped | |
|---|---|---|---|---|---|
| FUN_001be448 | 7/13 | reg:7 | - | registrador | [manual] |
| FUN_00108660 | 8/59 | reg:8 | global_solto float asm | near |  |

## Faixa C: Global solto, diferença de instrução (até 6 palavras) (10)

P1: global como campo de struct (relido, sai `lui/%lo`) ou `asm(".extern X, 4")` só nos que o jogo acessa por `gp` fora do delay slot; P3 se a ordem dos loads da mesma struct estiver trocada.

| função | dif/total | tipos | etiquetas | skipped | |
|---|---|---|---|---|---|
| FUN_00182260 | 2/16 | op:2 | global_solto virtual | registrador |  |
| FUN_00189fa8 | 2/19 | op:2 | global_solto float asm | near |  |
| FUN_001a2f90 | 2/27 | op:2 | global_solto float asm | near |  |
| FUN_00177090 | 3/19 | op:2, reg:1 | global_solto asm | ferramenta |  |
| FUN_001a5ff8 | 3/27 | op:2, imm:1 | global_solto asm | near |  |
| func_002A6BB8 | 4/9 | op:4 | global_solto asm | near |  |
| FUN_001b8e80 | 4/27 | op:4 | global_solto | near |  |

## Faixa D: Branch likely (beql no C, beq no jogo) (4)

Estrutura do `if`/saída: o jogo não preencheu o delay slot a partir do alvo. Tentar `result-if-else` e `if-return-movn` do mapa; P2/P4 não se aplicam.

| função | dif/total | tipos | etiquetas | skipped | |
|---|---|---|---|---|---|
| FUN_0017cd00 | 4/19 | likely:1, op:1, reg:2 | - | near |  |
| FUN_00193780 | 5/22 | op:3, reg:1, likely:1 | - | near |  |
| FUN_0019cd88 | 8/28 | reg:4, likely:1, op:3 | - | registrador |  |

## Faixa E: Diferença estrutural (instruções diferentes) (35)

Sem padrão novo claro; ficam para o permuter ou para leitura manual.

| função | dif/total | tipos | etiquetas | skipped | |
|---|---|---|---|---|---|
| FUN_0016cd10 | 2/17 | op:2 | - | near |  |
| FUN_0015dca0 | 2/26 | op:2 | - | near | [manual] |
| FUN_001c4f68 | 2/33 | op:1, reg:1 | - | near |  |
| FUN_002ba908 | 4/17 | imm:1, reg:1, op:2 | - | near |  |
| FUN_0019c588 | 4/50 | op:4 | float | near |  |
| FUN_001e7230 | 5/31 | op:2, reg_imm:1, reg:2 | float | near |  |
| FUN_00102420 | 6/28 | op:6 | - | near | [manual] |
| FUN_001a4840 | 7/14 | reg:3, op:2, reg_imm:1, imm:1 | - | near |  |
| FUN_00162de0 | 9/18 | reg_imm:1, reg:5, imm:1, op:2 | global_solto | near | [manual] |
| FUN_0018edf8 | 10/23 | op:10 | - | codegen |  |
| FUN_0038d0b8 | 11/14 | op:10, reg_imm:1 | - | codegen |  |
| FUN_00116e50 | 11/24 | op:11 | global_solto asm | near |  |
| FUN_00135728 | 12/23 | op:11, reg_imm:1 | - | near | [manual] |
| FUN_001a0e20 | 12/32 | reg_imm:4, reg:3, op:5 | - | registrador |  |
| FUN_00147e28 | 14/14 | reg_imm:2, reg:2, op:10 | - | registrador |  |
| FUN_00107290 | 16/25 | reg_imm:3, op:12, imm:1 | - | near |  |
| FUN_0018ac88 | 16/49 | reg:5, reg_imm:4, op:7 | global_solto asm | registrador |  |
| FUN_0017cc90 | 17/28 | reg_imm:8, reg:9 | virtual | codegen |  |
| FUN_0019d198 | 26/42 | imm:3, op:22, reg:1 | - | near | [manual] |
| FUN_00108860 | 27/52 | imm:5, op:17, reg:5 | global_solto asm | near | [manual] |
| FUN_00175c30 | 43/62 | imm:1, reg_imm:8, op:34 | - | codegen |  |


Atualização (09/12 tarde): `FUN_001cd490` fechada com P8 e enviada pela bancada (branch `manual/20261209`, incorporação rodando). `FUN_001aa720` já estava no main (lote automático); `FUN_001aa6a8` fechada com `base - (-soma)` (P8), enviada à `manual/20261209`.

**Correção (09/12 tarde):** o diff da varredura usa o rascunho de `near/`, não a versão do main. 29 dos 68 já estavam em C no main (com outra forma de escrever) e foram tirados das tabelas acima: func_002F2F68, FUN_002b7d18, FUN_00101620, FUN_001aa800, FUN_001ccca8, FUN_001cd120, FUN_002a8308, FUN_0019d8e0, FUN_0028a3c8, FUN_001016f8, FUN_001aa6d0, func_001036D8, FUN_0012e0f0, FUN_0019a118, func_001E02E0, FUN_001887d0, FUN_00102220, FUN_002a3878, func_001B6B90, FUN_002a4648, FUN_001633b0, FUN_0025a200, FUN_0019f790, FUN_001105c0, FUN_00173128, FUN_00106ee0, FUN_00141fc8, FUN_00173298, FUN_0018adc8. Moral: antes de tentar uma função, conferir `decomp/src/functions.tsv`.
