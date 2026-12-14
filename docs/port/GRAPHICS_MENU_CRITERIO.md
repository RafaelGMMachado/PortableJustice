# Menu: vídeo de fundo x áreas do jogo, e um critério honesto de comparação (5ª rodada)

Ferramentas: `tools/gs_prims.py` (lista de primitivas), `tools/gs_menu.py` (separação e métricas),
`tools/gs_compare.py` (`video_classes`, `agreement`, `split_agreement`), `tools/gs_report.py` (página).
Medidas de 2026-12-10, `python tools/gs_report.py local-data/gs-dumps local-data/sessoes`, 47 dumps,
tolerância ±8 inalterada. Nenhuma porcentagem oficial (coluna "±8") dos 47 dumps mudou em relação ao
relatório anterior (comparados um a um). A coluna e a seção novas só acrescentam.

Convenção: **FATO** = medido ou lido nos dados; **HIPÓTESE** = explicação ainda não confirmada.

## 1. Como separei o vídeo do que o jogo desenha

**FATO (primitivas, `gs_prims.py`).** Todo quadro dos dumps novos é feito em duas etapas: o jogo desenha uma
tela de 1280x448 em 16 bits (base 0, FBW 20) e, no começo de cada intervalo de VSync, 140 sprites de 32x32
reduzem 2:1 essa tela para o buffer de vídeo (640x224, bases 11200 e 8960 alternadas). No menu principal a tela
começa com 6 sprites sem mistura, texturizados de blocos PSMCT32 (4480, 5504, 5760, 6272, 6400, 6656) que
cobrem 100% de 1280x448; esses blocos são reenviados pela CPU (transferência host→local) em todo intervalo.
Depois vêm, com mistura alfa, o painel azul, a barra do item selecionado, os textos, o logo e o botão.
Isso é o vídeo (confirmado pela pessoa) e o que o jogo desenha por cima. Nos menus de personagem e no de
pausa não há essa camada (o fundo é textura estática ou 3D), e `find_video` não acusa vídeo.

**FATO (método de separação por pixel).** O dump é reproduzido duas vezes com o RGB desses envios trocado por
preto e por branco (alfa mantido). Pixel que não muda entre as duas imagens do port não mostra o vídeo
("jogo"); o que muda quase toda a faixa (≥240/255) é vídeo puro; o resto vê o vídeo através de uma camada
translúcida ("misto"). Os dois cortes (16 e 240) são escolhas minhas (**HIPÓTESE**: ~6% e ~94% de vídeo
visível), constantes em `gs_compare.py`. A classe vem do port, não da captura: se o port desenhasse a UI no
lugar errado, a máscara acompanharia o port.

**Limites do método.** (a) "Jogo" é só o que não deixa o vídeo aparecer: o painel azul translúcido (30% do
quadro) cai em "misto", não em "jogo". (b) Só vale para VSync sem herança do que foi renderizado antes do dump
(`herdado` = 0); nos VSync 0 e 1 o vídeo ainda é o do PCSX2 e a classe sairia toda "jogo", por isso a tabela
por VSync só mostra o total neles. (c) O vídeo é achado por regra geométrica (sprites sem alfa, PSMCT32,
cobrindo a largura e ≥95% da caixa); que seja mesmo um vídeo é **HIPÓTESE** nos dumps que a pessoa não
confirmou (`…230018`, `…200205`, `…235615` também acionam a regra).

**Rótulos (FATO, pelo screenshot embutido em cada dump).** Dois dos rótulos da lista da tarefa não batem com
as capturas: `…193701` é jogo com HUD (chefe Darkseid), não o menu principal, e `…193725` é o menu de pausa
sobre o jogo parado, não os poderes do Superman. Os menus principais são `…193639` e `…194642`; os poderes do
Superman, `…193717` e `…194620`. A tabela está em `gs_menu.MENUS`.

## 2. Números por dump (±8, VSync usado, parcela do quadro entre parênteses)

| dump | o que é | total | só jogo | misto | só vídeo | fora do vídeo |
|---|---|---|---|---|---|---|
| 193639 | menu principal | 88,8 | 80,0 (7,6) | 92,7 (29,9) | 88,0 (62,4) | 90,1 |
| 194642 | menu principal, outro instante | 72,8 | 79,4 (7,7) | 76,8 (29,9) | 70,0 (62,4) | 77,3 |
| 193717 | poderes do Superman | 92,1 | 92,1 (100) | – | – | 92,1 |
| 194620 | poderes do Superman, outro instante | 91,7 | 91,7 (100) | – | – | 91,7 |
| 193725 | pausa sobre o jogo parado | 93,3 | 93,3 (100) | – | – | 93,3 |
| 193701 | não é menu: jogo com HUD | 89,8 | 89,8 (100) | – | – | 89,8 |

Sem camada de vídeo, tudo é "jogo" e o número é o total.

## 3. O que a comparação consegue provar (limites medidos)

**Entre instantes do mesmo menu (193639 x 194642), onde os dois mostram a mesma camada:**

| camada | parcela | captura x captura | port x port | port x captura (cada dump) |
|---|---|---|---|---|
| jogo | 7,6% | 98,1% | 97,8% | 80,0 / 79,9 |
| vídeo | 62,4% | **20,0%** | 19,8% | 88,0 / 70,0 |

- **FATO:** o vídeo muda tanto entre os instantes que nem o PCSX2 concorda consigo mesmo (20% dos pixels de
  vídeo a ±8). Logo, qualquer porcentagem de vídeo contra uma captura de outro instante mede o relógio do
  vídeo, não o port. A diferença 88,0 x 70,0 do mesmo menu é só isso.
- **FATO:** a UI do menu é a mesma nos dois instantes (98,1% entre capturas) e o port a desenha igual nos dois
  (97,8%). A diferença de 80% contra a captura não é variação do jogo.
- Poderes do Superman (193717 x 194620, tela inteira): captura x captura 99,3% (a "respiração" é desprezível
  a ±8); port x port 88,3%; port x captura 92,1 / 91,7. **FATO:** o port não repete o mesmo quadro nos dois
  dumps como o PCSX2 repete (99,3 x 88,3). **HIPÓTESE** (não confirmada nos poderes): o jogo desloca a UI em
  1 a 2 linhas da tela 1280x448 em quadros alternados (lido nas caixas das primitivas do menu principal, ex.:
  412/413, 392/394), e o port reproduz essa alternância mas o dump é de uma fase só.

**Limite da composição (a medida mais importante).** Coluna "limite" da página: a memória do PCSX2 no começo do
dump, composta pelo port **sem desenhar nada**, contra a mesma captura:

| dump | jogo | vídeo | total |
|---|---|---|---|
| 193639 | 80,0 | 99,1 | 96,2 |
| 194642 | 79,7 | 98,8 | 96,0 |
| 193717 | 92,1 | – | 92,1 |
| 194620 | 92,4 | – | 92,4 |
| 193725 | 92,4 | – | 92,4 |

- **FATO:** mesmo sem nenhum desenho do port, as áreas do jogo do menu principal só chegam a ~80% e as dos
  menus de personagem a ~92% contra a captura. O port no VSync usado fica praticamente no mesmo valor
  (80,0 x 80,0; 79,4 x 79,7; 92,1 x 92,1). Um limiar de 95% "só jogo" não pode ser atingido por nenhum
  desenho, certo ou errado, com a composição de hoje.
- **FATO:** o vídeo da memória inicial bate 99% com a captura (mesmo instante); o do port, de 3 quadros
  depois, bate 88% e 70%.

**O desenho do port nas áreas do jogo parece correto (medida avulsa, só no `…193639`, script fora do git).**
Lendo a tela 1280x448 (PSMCT16, base 0) da VRAM no começo do dump (PCSX2) e no fim do replay (port), nos pixels
que não dependem do vídeo: 95,6% idênticos bit a bit, 99,95% a ±1 em 5 bits. Os 4,4% restantes incluem a barra
de seleção que pulsa. Portanto não encontrei erro de desenho do port (bordas, texto, filtro, TEXA/alfa) que
justificasse mexer no renderizador; **não alterei `port/graphics`**.

**Onde está a diferença nos 80% (HIPÓTESE, não corrigida).** No dump `…193639`, a memória do PCSX2 (buffer
11200) bate com o buffer 8960 do port (100% a ±8 nos pixels de jogo no tamanho 640x224) e não com o 11200
(65%): o texto está 1 linha da tela maior deslocado conforme a fase do quadro. Contra a captura, a imagem
da composição (campo esticado de 224 para 480 linhas) é o gargalo: testando em `…193639`, entrelaçar os dois
buffers (A/B, 448 linhas, esticado com deslocamento 0,5) subiu "jogo" de 79,2% para 86,2% e o total de 94,7%
para 95,9%, sem chegar perto de 95% no jogo. Não mudei a composição (`gs_replay.cpp`): mudaria todos os 47
dumps e a hipótese não está fechada. A fase do VSync também pesa pouco: no VSync 3 (mesmo campo da captura) o
"jogo" é 82,5% (193639) e 82,4% (194642), contra 80,0 e 79,4 no VSync 2.

## 4. Critério (DECIDIDO em 2026-12-10: opção A)

**DECIDIDO (2026-12-10, pela pessoa):** vale a **opção A**. No menu só vale a região fora do vídeo (jogo + misto);
o vídeo é ignorado na decisão; o limiar da região é relativo ao limite da composição do próprio dump
("port ≥ limite − 2 pontos"). O limiar ±8 não muda. Não reabrir. Implementação (6ª rodada):
`gs_menu.criterion_a` (margem `CRITERIO_A_MARGEM = 2`), campo `criterio_a` de `gs_menu.measure` (em
`resumo.json`) e, na página `gs_report`, a coluna "critério A (menu)" ("passa"/"não passa" com os números) na
tabela principal e na tabela de menus; as colunas anteriores continuam. Os números da reavaliação estão na
seção 6. O texto abaixo é o das opções como foram apresentadas na 5ª rodada.

Não mudei o limiar ±8 e não escolhi frame por porcentagem (a regra continua "primeiro VSync sem herança").
Opções, com os números acima:

- **A (ESCOLHIDA, ver acima):** no menu, só vale a região "fora do vídeo" (jogo + misto); o vídeo é **ignorado** na
  decisão (não comparado a pixel; no máximo conferir por outro método, ex.: o port decodifica o mesmo
  quadro enviado pela CPU). O limiar da região deve ser relativo ao limite da composição do próprio dump, não
  fixo: "port ≥ limite − 2 pontos". Hoje: 193639 80,0 x 80,0; 194642 79,4 x 79,7; poderes 92,1 x 92,1 e
  91,7 x 92,4; passam. Como "jogo" tem só 7,6% do quadro e o misto depende do vídeo, vale registrar os dois.
- **B:** limiar fixo (ex.: jogo ≥ 95%). Hoje ninguém passa, nem a memória do PCSX2 composta pelo port (80%/92%);
  só faria sentido depois de resolver a composição (item 5).
- **C:** comparar o jogo contra a **memória do PCSX2 no mesmo campo** (não contra o PNG), eliminando a
  composição do erro. Exige escolher o buffer/fase certa (item 3) e depende de a hipótese da fase se confirmar.

## 5. O que ainda difere e próximo passo

1. Composição campo → 640x480: o maior erro nas áreas do jogo (80% / 92% sem desenho). Próximo passo:
   investigar como o PCSX2 monta a captura (entrelaçamento/mistura dos dois campos, 86% de teste) com
   `gs_replay --base` nos dois buffers, e então decidir mexer em `gs_replay.cpp`.
2. Vídeo: só comparável no mesmo instante (a memória inicial). Para comparar o port ao vídeo, o caminho é
   conferir o quadro enviado pela CPU, não o PNG.
3. Fase da UI (deslocamento de 1 a 2 linhas por quadro): confirmar nos poderes e no pausa.
4. Renderizador da gravação: **não verifiquei**. Não há `.ini` do PCSX2 em `local-data` (procurei nas
   quatro primeiras camadas), então não afirmo que os dumps novos foram gravados em Software; a página não
   diz mais "hardware" no texto de introdução.

## 6. Reavaliação do critério A (6ª rodada, 2026-12-10)

Critério (DECIDIDO, seção 4): região fora do vídeo (jogo + misto); passa se port ≥ limite − 2 pontos; limite = a memória do
PCSX2 do próprio dump composta pelo port sem desenhar; ±8 inalterado. Na página: coluna "critério A". Medidas dos 47 dumps,
`gs_report` duas vezes com saída idêntica (148 arquivos iguais byte a byte); os números oficiais dos 47 dumps são os da 5ª
rodada (nenhum mudou: a composição do padrão não mudou, ver `GRAPHICS_RESEARCH.md` 6.5).

| dump | port fora do vídeo | limite fora do vídeo | critério A | só jogo (informativo) |
|---|---|---|---|---|
| 193639 menu principal | 90,1 | 91,5 | **passa** (−1,4) | passa (80,0 x 80,0) |
| 194642 menu, outro instante | 77,3 | 91,2 | **não passa** (−13,9) | passa (79,4 x 79,7) |
| 193717 poderes | 92,1 | 92,1 | **passa** | passa |
| 194620 poderes, outro instante | 91,7 | 92,4 | **passa** (−0,7) | passa |
| 193725 pausa | 93,3 | 92,4 | **passa** | passa |
| 193701 (jogo com HUD, não é menu) | 89,8 | 92,3 | não passa (−2,5) | não passa |

Com a composição por tecelagem dos dois campos (`--weave`, experimento, não é o padrão) os limites sobem (jogo 85,5 / 85,6 nos
menus; poderes 94,7; pausa 95,0) e o resultado do critério A é o mesmo, exceto `193701` que passa (90,9 x 92,8).

**FATO / achado novo.** O critério A "fora do vídeo" reprova o `194642` por causa do **misto**: a camada translúcida mostra o
vídeo, e o limite usa o vídeo do mesmo instante da captura, o port usa o de 3 quadros depois (vídeo contra captura de outro
instante: 20% de acordo, seção 3). Só a classe "jogo" passa nos dois menus principais. **Não mudei a decisão**: está registrada
a coluna da região escolhida pela pessoa e, ao lado, "só jogo" como informação. Se a pessoa quiser, a opção mais próxima do
espírito de A é excluir também o "misto" onde o vídeo é visível por mais de X% (HIPÓTESE; não implementado).

**Atualização do item 5.1 da seção anterior:** a composição foi investigada (`GRAPHICS_RESEARCH.md` 6.5): o weave dos dois campos
é o que a captura mostra nas áreas paradas (jogo 80 → 86–87% no `193639`), mas piora cenas que se mexem; o desentrelaçamento do
PCSX2 parece adaptativo por movimento (HIPÓTESE). O teto de ~80% dito acima era da composição de um campo só.
