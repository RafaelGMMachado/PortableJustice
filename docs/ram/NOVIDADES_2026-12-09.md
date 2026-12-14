# JLH (SLUS-21304): novidades desde o relatorio de 2026-12-08

Complemento de `RELATORIO_mapeamento_2026-12-08.md`. Tudo aqui foi visto nos dados das sessoes
(`local-data/sessoes/`), amostradas a ~57/s. Enderecos e offsets sao os do relatorio.

## Ids de heroi (struct do jogador, +0x00)
0 = Superman, 2 = Batman, 3 = Wonder Woman, 6 = Zatanna.

## Custo de energia por poder
Sessao `20261209_000356`, savestate com os poderes no rank maximo. Custo = queda de jogador+0x44.
O mesmo botao deu sempre o mesmo custo (variacao de no maximo 1).

| Botao (ator+0x708) | Wonder Woman | Zatanna |
|---|---:|---:|
| 0 (X)        |  31 |  83 |
| 1 (bola)     |  68 |  52 |
| 2 (triangulo)| 129 |  37 |
| 3 (quadrado) |  89 |  59 |
| 4 (R1)       |  23 | 142 |

Os custos diferem dos de Superman/Batman do relatorio, medidos em outro rank.

## Detalhes do disparo de poder
- Acao (ator+0x784) vira 0x11 e a energia cai logo em seguida.
- ator+0x708 pode ainda ter o valor anterior (ou -1) nas primeiras amostras: ler alguns quadros depois.
- O parceiro controlado pela IA usa os mesmos campos (acao 0x11, +0x708, custo na energia).

## Queda de heroi (sessao `20261209_000029`)
- Vida chega a 0 e a acao vira 0x0C na mesma amostra.
- Se o heroi caido era o controlado, as flags de controle (0x3FB1C9 / 0x3FB1C8) passam ao parceiro
  na mesma amostra. Reforca que 0x1CD1E0 e a troca por queda [hipotese: nao conferido por breakpoint].
- Com um so caido, ele nao voltou sozinho nos ~31 s observados.
- Com os dois caidos, a fase recarrega: contador de cargas (0x3F6F50) 1 -> 2, telas de loading,
  ponteiros de ator vao a 0 e voltam com enderecos novos, vida cheia.

## Ainda em aberto
Funcao que grava a posicao, funcao que desconta a energia e funcao de disparo de cada poder.

## Dumps GS novos (pasta snaps; copias em cada sessao)
- 20261208_235608: 20261208235615 20261208235634 20261208235731 20261208235831 20261208235843 20261208235849 
- 20261209_000029: nenhum
- 20261209_000328: nenhum
- 20261209_000356: 20261209000411 20261209000420 20261209000432 20261209000440 20261209000506 20261209000517 

## Sessoes 20261209_000645 e 20261209_000823 (mais herois)

Demais ids: 1 = Martian Manhunter, 4 = Flash, 5 = Green Lantern (John Stewart), 9 = Green Arrow,
10 = Aquaman, 11 = Hawkgirl, 12 = Huntress. Faltam 7 (Kyle Rayner) e 8 (Hal Jordan).

| Heroi | X | bola | triangulo | quadrado | R1 |
|---|---:|---:|---:|---:|---:|
| Martian Manhunter | 116 | 179 | 308 | 162 | 20 |
| Flash | 109 | 248 | 143 | 81 | 165 |
| GL John Stewart | 30 | 173 | 15 | 202 | 176 |
| Wonder Woman (outro save) | 228 | - | 247 | 188 | - |

**Correcao:** o custo nao e fixo por poder. A Wonder Woman gastou 31/129/89 num save e 228/247/188
em outro (X/triangulo/quadrado). Provavel dependencia de rank/boost [hipotese].

Green Arrow, Aquaman, Hawkgirl e Huntress usaram poderes com custo 0, provavelmente por cheat de
energia infinita ligado [hipotese]. Os campos de acao/botao funcionaram igual para todos.

A barra de super chegou no maximo a 69; o estado cheio continua sem registro.
Ha combate contra Darkseid na 000645 (dados do ator do chefe gravados, ainda nao analisados).

Dumps GS: 000645: 20261209000716 (Darkseid), 20261209000737 (fogo).
000823: 20261209000856 000946 000958 001150 001315 001320 (efeitos de poderes).

## Sessao 20261209_001647 (Hal Jordan e Kyle Rayner)

Com ela os 13 herois (ids 0-12) tem uso de poder registrado.

| Heroi | X | bola | triangulo | quadrado | R1 |
|---|---:|---:|---:|---:|---:|
| Hal Jordan (8) | 83 | 143 | 63 | 180 | 155 |
| Kyle Rayner (7) | 83 | 143 | 63 | 180 | 155 |

Os dois gastam exatamente o mesmo e as duracoes batem quadro a quadro (diferenca <= 0,03 s):
provavelmente compartilham os poderes no codigo [hipotese].
