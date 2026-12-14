# port/

Port nativo para PC, construído sobre o código de `decomp/src` (usado sem alterações) mais camadas de
plataforma. Nada daqui entra no build do decomp: o `decomp/` continua dando o SHA-256 da referência.

| Pasta | Conteúdo previsto |
|---|---|
| `game/` | cola entre o código decompilado e o port (ponto de entrada, laço principal, substituições de funções do SDK) |
| `platform/` | janela, tempo, threads, memória (o equivalente ao kernel/SDK do PS2) |
| `graphics/` | camada GS/GIF/VIF/VU1 ou renderizador novo (o jogo envia pacotes GIF e microcódigo VU1) |
| `audio/` | SPU2/IOP ou substituição do middleware de áudio (Seidel) e do Bink |
| `input/` | controles (pad do PS2 -> teclado/controle do PC) |
| `filesystem/` | leitura dos arquivos do jogo extraídos da ISO do próprio usuário (CDVD -> sistema de arquivos) |

O port anda em paralelo ao decomp. O que não depende do código do jogo em C começa já: a camada
gráfica (`graphics/`, ver [`GRAPHICS_RESEARCH.md`](../docs/port/GRAPHICS_RESEARCH.md)), testada com dumps
do GS e com o PS2Recomp (GPL-3.0) como referência de comportamento, sem copiar código dele. O código do
jogo em si (`game/`) só é portado por subsistema fechado.

## O que existe hoje

| Pasta | Existe | Falta |
|---|---|---|
| [`graphics/`](graphics/README.md) | replay de dumps do GS (D3D11, 32 bits) e interpretador do VU1 | ver o README da pasta |
| [`platform/`](platform/README.md) | arena de memória do EE (32 MB + scratchpad, KSEG0/KSEG1, limites), relógio (contadores do EE), esboço de threads/semáforos; **decisão: base + deslocamento** (medida no README da pasta) | escalonador, event flags, alarmes, DMA/INTC/SIF, códigos de retorno do SDK |
| [`filesystem/`](filesystem/README.md) | `cdrom0:`/`cdrom:`/`host0:`/`mc0:` -> pastas, sem caixa, `;1`, `\` e `/`; leitura por arquivo, por setor e por LSN (mapa sintético ou TSV) | escrita, handles/`lseek`, leitura assíncrona, LSN reais da ISO |
| [`input/`](input/README.md) | buffer do `scePad` (digital/analógico/DualShock 2 com pressão), teclado e XInput -> pad, tabela de mapeamento em arquivo (`pad_default.cfg`, proposta) | ligação com `scePad*`, vibração, multitap, remapeamento em tempo de execução |
| [`game/`](game/README.md) | água: a tarefa "runwater" inteira, com o C de `decomp/src` e a `FUN_00100000` reescrita; script: o agendador (tarefa "Script") e o `free` do jogo, só com C de `decomp/src`; objetos: as três tarefas por quadro, com objetos falsos | ligação com o resto do jogo, desenho da água, interpretador de scripts, os outros subsistemas |
| `audio/` | só o diretório | tudo |

Cada ferramenta compila com `python tools/build_port.py [ee_tool|fs_tool|pad_tool|gs_replay|vu1_tool|water_tool|script_tool|objects_tool]` (sem argumento: todas) e tem testes em
`tests/test_port_*.py` (`python -m unittest discover -s tests`). Para o replay gráfico, na raiz do repositório:

```
python tools/build_port.py gs_replay
python tools/gs_replay.py "local-data/gs-dumps/<dump>.gs.xz"
python tools/gs_report.py local-data/gs-dumps local-data/sessoes    # página port x PCSX2 (com regiões) em local-data/build/gs-report/
```

O port é de 32 bits (i386) primeiro (ver [`PORTABILITY.md`](../docs/PORTABILITY.md)).

A ordem do port por subsistema segue o [`CLOSURE.md`](../docs/progress/CLOSURE.md) (`decomp/tools/closure.py`).

## Situação por subsistema (14/12/2026)

| Subsistema | Funções que faltam em C | Com o Flash separado | Situação |
|---|---:|---:|---|
| água | 1 (reescrita no port) | 1 | simulação pronta; falta desenhar e ligar ao jogo |
| script (agendador) | 0 | 0 | pronto, conferido com o código original |
| objetos | 0 | 0 | as três tarefas prontas, conferidas com o código original; faltam os métodos dos objetos |
| câmera | 108 | 108 | primeiro candidato a fechar |
| partículas | 1.020 | 113 | |
| áudio | 1.021 | 126 | |
| HUD | 1.026 | 162 | |
| save | 1.008 | 180 | |
| render, frontend, personagem, sincronia, carga de fase e entrada | 1.025 a 2.282 | 805 a 2.109 | |

**Flash.** Os menus usam um player SWF: `FUN_0032e748` é o laço de tags. O carregador de recursos o chama, e ele
alcança quase todo o jogo por ponteiros. "Com o Flash separado" é a conta parando em `FUN_0032e748` e
`FUN_00334b58`: o que falta em comum aos 10 subsistemas grandes cai para 96 funções. No port, até o
player existir, uma ligação provisória e anotada pode ocupar o lugar dele.

**Argumentos e retornos omitidos.** Um C que casa no PS2 pode dar errado no PC: se ele omite um argumento ou um
`return`, o registrador do MIPS ainda tem o valor certo, e a pilha do i386 não. Foi o caso de `FUN_0017c7e8`,
`FUN_0019d150` e `FUN_00171f48`, corrigidas sem perder o casamento. Em 14/12 as chamadas diretas foram comparadas
com as definições e com o código original: objetos, câmera e a base comum estão corrigidos, e cerca de 330 arquivos
de outros subsistemas ainda têm algo a corrigir ou conferir. Antes de portar um subsistema, repita a comparação.
A correção é no C, não no port.
