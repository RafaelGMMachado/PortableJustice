# JLH PS2 (SLUS-21304): o que já está mapeado em execução (2026-12-08)

Substitui `sessao_2026-12-08.md`. Endereços virtuais do EE.

## Como foi obtido

- Duas sessões gravadas no PCSX2 por PINE (`tools/sessao_port.py`), cerca de 60 amostras/s, em
  `local-data/sessoes/`: `20261208_232259` (2 min) e `20261208_233920` (3,5 min, e1l1a e começo de e1l1b),
  com Superman à esquerda e Batman à direita.
- Leitura estática do `.text` e das cópias de RAM das sessões. **Nenhum breakpoint foi usado.**

Confiança: **[D]** visto nos dados em execução; **[C]** lido no desassembly ou na RAM; **[H]** hipótese.

## Resposta ao que foi pedido

| Pedido | Resultado |
|---|---|
| Atualização do personagem por quadro | `FUN_001c2160` [C]; o caminho até ela a partir de `runObjects` é [H] |
| `FUN_001099e0` é a câmera? | Sim, chamada pela tarefa por quadro `camera` [C] |
| Quem escreve a posição | **Em aberto** (endereço da posição achado) |
| Vida, energia, dano | dano e regeneração achados; **gasto de energia em aberto** |

## Tabela de tarefas por quadro [C]

Registro: `FUN_00148240(função, prioridade, nome)`. Tabela em RAM a partir de `0x561580`, 16 bytes por entrada.

| Prio | Função | Nome no jogo | Prio | Função | Nome no jogo |
|---:|---|---|---:|---|---|
| 0 | `0x1BB850` | runwater | 28 | `0x14BE00` | drawFloorSprites |
| 0 | `0x160310` | gameSetObjectVis | 29 | `0x160408` | gameDrawAutoMap |
| 1 | `0x15EC98` | gameMiscSync | 30 | `0x160430` | gameDrawWorld |
| 10 | `0x183A58` | runObjects | 50 | `0x1694A0` | HUD Run |
| 11 | `0x15F5F8` | camera | 51 | `0x1694F0` | HUD Draw |
| 12 | `0x172488` | transformSceneLight | 65 | `0x18A9F8` | drawParticles |
| 15 | `0x18BF70` | updateParticles | 125 | `0x171F18` | Script |
| 21 | `0x1831D8` | drawObjects | | | |

Câmera: `0x15F5F8` chama `FUN_001099e0` se `*(u32*)0x3FABF8 != 0` e `*(s8*)0x3F7D52 == 0`. A chamada em
`0x117530`, no laço principal, está num laço contado de preparação, não no laço de cada quadro.

## Ator do herói (classe `0x3B67D8`)

Ponteiros: `0x6C2DCC` (esquerda) e `0x6C2E84` (direita).

| Desloc. | Tipo | Conteúdo |
|---|---|---|
| `+0x38`, `+0x3C` | f32 | posição X e Y [D] |
| `+0x40` | f32 | altura [H] |
| `+0x1E0` | f32 | cópia da vida, escrita em `0x1C23E8` [C, D] |
| `+0x214`, `+0x218` | f32 | velocidade X e Y, unidades/s [D] |
| `+0x368` | u32 | índice do jogador [C] |
| `+0x3C8`, `+0x3CC` | s16, u32 | intervalo de esvaziamento do super; super cheio [C] |
| `+0x708` | s32 | último poder, pelo botão: 0=X, 1=O, 2=Triângulo, 3=Quadrado, 4=R1 [D] |
| `+0x784` | u32 | ação; `0x11` = usando poder [D] |

`FUN_001c5478` lê e escreve a velocidade (35 chamadas, de funções de estado a partir de `0x1CE5A0`) [C].

## Struct do jogador (`0x6C2D60 + i*0xB8`)

| Desloc. | Conteúdo |
|---|---|
| `+0x00` | u8, herói em campo (0 Superman, 2 Batman) [D] |
| `+0x06` | u8, barra de super 0–100 [D] |
| `+0x0C` / `+0x10` | f32, vida / máxima [D] |
| `+0x14` | vida antes do último dano [C] |
| `+0x18` | reserva do último dano, devolvida aos poucos [C, D] |
| `+0x44` / `+0x48` | f32, energia / máxima [D] |
| `+0x4C` | reserva de energia a devolver [C] |

## Funções

### Vida e energia

| Função | Papel |
|---|---|
| `0x1C4690` (ator, f32) | aplica dano [C, D: 16 de 18 quedas com `+0x18` igual à queda]. Caminho: `FUN_001c2160` → `0x1C3B88` → ela |
| `0x12E6D8` | regeneração de vida e energia; não regenera energia na ação `0x11` [C] |
| `0x1CC720` / `0x1CC740` | grava / lê vida máxima [C] |
| `0x1CC760` / `0x1CC790` | grava (limitada à máxima) / lê vida [C] |
| `0x110C88` / `0x110D30` | enchem vida / energia e marcam um bit; provável cheat [H] |
| `0x12C92C` (em `0x12C1F0`) | enche a energia numa condição não identificada [C] |
| `0x1C2BA0` | inicia a struct do jogador [H] |

### Troca de controle

| Item | Papel |
|---|---|
| `0x3FB1C9` / `0x3FB1C8` | controlando a esquerda / direita [D, várias trocas seguidas] |
| `0x1CCE40` | inverte o controle [C] |
| `0x1CCE68` (i) | lê a flag do jogador i [C] |
| `0x1CD440` | troca com som, chamada por `FUN_001c2160`; provável troca pelo botão [H] |
| `0x1CD1E0` | troca e ajusta os dois, chamada pela atualização e por `0x1C3B88`; provável troca na queda [H] |

### Barra de super

Limiares dos 5 segmentos em `0x3F8838`: 19, 39, 59, 79, 100 [C]. Máximo visto: 70 (nunca encheu).

| Função | Papel |
|---|---|
| `0x1C4C88` (ator, pontos) | soma, limita a 100; em 100 liga `ator+0x3CC` [C, D] |
| `0x1C4EF8` (ator) | esvazia 1 ponto por intervalo [C] |
| `0x1C4DF8` (ator) | com o super cheio, desce a barra por segmentos [C] |

## Poderes observados [D]

Custo de energia medido na sessão 2, com os ranks do início do jogo.

| Herói | Botão (índice) | Usos | Custo |
|---|---|---:|---:|
| Superman | X (0) | 3 | ~29 |
| Superman | O (1) | 1 | ~89 |
| Superman | Quadrado (3) | 3 | 25 |
| Batman | X (0) | 2 | 25 |
| Batman | O (1) | 1 | 80 |
| Batman | Triângulo (2) | 3 | 40 |

## Inimigos e fase

- `[[0x3FAD40]+0xC]`: último inimigo atingido. `+0x2C` nome do tipo, `+0x444` vida. Visto: `Ai_Robot`,
  classe `0x3C2CA0` [D].
- `[[0x3FBB98]+0xC]`: chefe da barra fixa (mapa do RetroAchievements; não apareceu nestas sessões).
- Fase em `0x5ADD48`; `0x3F6F50` conta carregamentos. Visto `e1l1a` → `ldrand5` → `loadscrn` → `e1l1b` [D].

## GS dumps (11, em `gs/` de cada sessão)

| Sessão / hora | Cena |
|---|---|
| 1 / `232341` | Super Breath |
| 1 / `232401` | esfera de power-up, caixa de texto transparente, checkpoint |
| 1 / `232432` | fogo no canto, inimigo, herói no ar |
| 2 / `233950` | Heat Vision |
| 2 / `234002` | Super Breath com a esfera |
| 2 / `234011` | esfera de power-up |
| 2 / `234031` | onda de impacto azul, inimigo atordoado |
| 2 / `234057` | item brilhante roxo, fogo ao fundo |
| 2 / `234120` | explosão sobre o herói, texto de itens |
| 2 / `234140` | inimigo em chamas, barra de vida do inimigo |
| 2 / `234219` | fogo e destroços, barra de super parcial |

## Em aberto

1. Quem escreve a posição (`ator+0x38`): breakpoint de escrita.
2. Quem desconta a energia: breakpoint de escrita em `0x6C2DA4`.
3. Função que dispara cada poder.
4. Queda e volta do herói (não foi gravada).
5. Super cheio; chefes; subida de nível e compra de poder.
6. Os outros heróis (só Superman e Batman foram gravados).
7. Dumps de água, névoa e seleção de personagem.
