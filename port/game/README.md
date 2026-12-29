# port/game

Código do jogo no PC, por subsistema fechado: o C vem de `decomp/src` sem alterações e aqui fica só o que não
tem forma em C.

## Quadro do jogo

`game_tool` junta num programa só a lista de tarefas do jogo, a leitura dos controles e as tarefas portadas. Um quadro (`run_frame`, em
[`game_loop.cpp`](game_loop.cpp)) calcula os passos de lógica (1 ou 2), roda em cada um as tarefas que não são de
desenho (`FUN_00116ec0`) e, no fim, roda as de desenho uma vez (`FUN_00148530`).

A tarefa "camera" roda no mesmo quadro, depois de "runObjects": lê a posição, a altura e o ângulo dos heróis nos
objetos que as outras tarefas mantêm, e os volumes de desenho que ela monta são os que "drawObjects" usa.

As globais do jogo são definidas uma vez só, em [`globals.cpp`](globals.cpp), com os valores iniciais do executável, e
valem para todas as ferramentas desta pasta. Uma segunda definição é erro de ligação.

```
python tools/build_port.py game_tool
local-data/build/port/game_tool.exe selftest             # ordem, passos, pausa e mudança da lista no meio do laço
python -m unittest tests.test_port_game                  # contra o código original
python -m unittest tests.test_port_flash                 # a troca de quadro dos filmes Flash
```

O teste executa o trecho correspondente do laço principal (`FUN_001171a8`, 0x00117A9C a 0x00117B0C) e compara, a cada
quadro, a ordem das chamadas, a lista de tarefas, os controles, as superfícies de água, as vagas do script, o estado
dos objetos, o do fim de cada passo e o da câmera, em casos aleatórios e a partir de savestates locais. Os casos rodam em até 4 processos.
Além dos de `local-data/savestates`, o quadro roda nos savestates de `local-data/savestates-extra.txt` (um caminho por linha), se
esse arquivo existir.

Vêm de `decomp/src` sem alterações:

- **controles:** `FUN_0018a390` e as três que ela chama (zona morta, repetição, tempo de controle parado);
- **fim de cada passo:** listas de jogadores (`FUN_00162668`), contagem para o fim de jogo e a tarefa "deathTask"
  (`FUN_001627b0`, `FUN_001628f8`, `FUN_00162950`) e vibração (`FUN_0018a308`, `FUN_0031cc08`).

No lugar do console, [`controls.cpp`](controls.cpp) traz a leitura (`FUN_0031ca48`, a partir de um buffer no formato
do `scePad`) e o nome de cada porta (`FUN_0031c978`), comparadas com o original.

Provisório:

- A tarefa do menu principal (`FUN_0014fa38`), a cena, o memory card, o retângulo de escurecimento e o motor
  do controle só registram a chamada. Objetos e scripts são falsos, inclusive os heróis: a posição e a altura são
  lidas pelos métodos do jogo, mas nada os move.
- Os buffers dos controles vêm do caso de teste: falta um programa que os preencha do teclado e do XInput
  ([`port/input`](../input/README.md)) e que mande a vibração ao controle.
- `run_frame` é só o meio do laço principal. `FUN_001171a8` já está em C, mas carga de fase, vídeo, troca de buffers e
  limite de tempo dependem de partes que o port ainda não tem.

## HUD

A tarefa "HUD Run" (`func_001694A0`, prioridade 50) atualiza as janelas da HUD (só a que tem o foco, se houver uma),
fecha as que acabaram, renumera as que dividem o mesmo nome e conta os quadros da vida do inimigo mostrada a cada jogador,
soltando a referência a ele no fim. É o C de `decomp/src`; [`hud.cpp`](hud.cpp) lê o caso e guarda o estado.

A tarefa "HUD Draw" (`FUN_001694f0`, prioridade 50, de desenho) desenha, nesta ordem: barra do chefe (`FUN_0016abf0` e
`FUN_0016a580`), painéis dos jogadores com vida, energia, pontos e menu de poderes (`FUN_00168728`), convite para entrar
(`FUN_00168000`), janelas, ícone de gravação (`FUN_00169dd8`) e controle desligado (`FUN_001691a8`). Texto com ajuste
entre letras, molduras e sprites também são o C de `decomp/src`. O teste compara cada pacote do GS byte a byte, em 40
casos inventados e nos savestates, nos três modos de imagem. [`hud_draw.cpp`](hud_draw.cpp) lê o caso e faz as
fronteiras; `cosf` e `sinf` estão em [`math.cpp`](math.cpp), só até 50 radianos.

Dois detalhes do console que o port repete com `decomp/include/ee_float.h` (só no PC; no MIPS nada muda): divisão por
zero dá o maior float, e converter um float grande demais para inteiro satura.

Provisório:

- **Janelas:** a lista vem do caso e os métodos são falsos, conferidos dos dois lados com o `this` recebido. As duas
  classes que aparecem nos savestates não foram portadas, e a atualização de uma delas (`FUN_0016fb30`) ainda é asm.
- **O que a "HUD Draw" mostra** vem do caso: fontes, imagens, textos, molduras, poderes e inimigos. A carga deles, a
  tabela de textos (`FUN_001aa2a0`), o memory card (`FUN_0031c4c0`) e a janela "controle desligado" (`FUN_0016d020`)
  são falsos, e o pacote não chega ao GS: ainda não há imagem na tela.
- **`FUN_0025a200`** (troca o inimigo mostrado) só funciona aqui para soltar: ela reconhece um ator válido pela
  faixa de endereços do PS2. Quem for ligar um inimigo no PC precisa resolver isso antes.
- **Controles 2 e 3:** com um jogador neles, o painel lê além das tabelas de dois jogadores. Os casos inventados
  escondem o painel nessa situação; o port não a trata.
- **`FUN_0017c390`** (new) devolve memória do PC zerada; o free do port ainda é o do jogo e não conhece esses blocos.

## Cenário

A tarefa de prioridade 30 (`FUN_00160430`) põe o ponto de referência das distâncias 600 unidades à frente da câmera,
percorre a árvore do mapa cortando o que está fora da vista, monta o pacote do GS de cada objeto e desenha o céu. O
percurso, o pacote e o céu são o C de `decomp/src` (os pacotes saem iguais, byte a byte, aos do original).
[`world.cpp`](world.cpp) tem as fronteiras, que só registram a chamada.

Provisório:

- **Renderizador:** envio do pacote ao GS, pedido de textura, modelos do céu e as luzes dos objetos comuns
  (`FUN_001741c0`, `FUN_001740c8`). A luz corrente, que o céu e os modelos próprios mudam, já é a do jogo.
- **Mapa, texturas e céu** vêm do caso, porque a carga da fase não foi portada.

**Água** (flag `0x80`, `FUN_001b9260`): o desenho dá a cada objeto visível uma das superfícies, reusando a usada há
mais tempo, monta o pacote e, com `D_003FAA60 & 0x10`, solta um respingo, na altura do terreno, que ilumina a água. São as superfícies que a
tarefa "runwater" simula: a tabela dela é o próprio mapa. Nenhum savestate liga
o bit, então o respingo só foi comparado em casos inventados.

**Altura do terreno** (`FUN_001b5ec0`): procura as peças na grade de colisão do mapa e devolve o ponto mais alto dentro do
raio. O teste a compara no quadro, pelo respingo, e sozinha (`game_tool ground`), em pontos sorteados da colisão real dos dez
savestates e em mapas inventados. A grade vem do caso ([`ground.cpp`](ground.cpp)).

**Luzes pulsantes** (flag `0x8000`, `FUN_001bdac8`): cada luz à vista ocupa uma de 16 vagas, tomando a usada há mais
tempo, muda o raio conforme o modo (fixo, sorteado, em rampa, alternado) e entra na lista da célula do mapa em que está
(90 x 90, mais uma para as de fora), junto das luzes de outros sistemas. Com `D_003FB198`, também põe um brilho na lista
de desenho. O teste compara vagas, listas, brilhos, temporizadores e o sorteio. Os savestates têm só os modos 1 e 2.
Provisório:

- a lista de brilhos (`D_005EDD00`, 256) é desenhada e esvaziada pela tarefa "drawParticles". Sem ela, a lista enche, e
  os brilhos seguintes são descartados;
- o ruído do brilho (`D_004D5848`) e a textura vêm do caso: a partida do jogo (`FUN_00143ee0`) não foi portada;
- os vblanks (`D_003F7370`), que decidem a vaga mais antiga, são contados pelo `game_tool`, um por quadro.

Três coisas de `FUN_001bdac8` precisaram de variante fora do EE: a posição vai por valor a `FUN_0018c218`; o tremor do
brilho usa o endereço da vaga no console, não o do PC; e raio 0 dá o maior `float`, porque no EE `1/0` não é infinito.
`FUN_00173128` omitia o argumento de `FUN_001730a8`. `FUN_001731d0`, gêmea dela e ainda fora do port, tem o mesmo
defeito, e vários outros arquivos chamam `FUN_0018c218` com ponteiro: corrigir quando forem portados.

**Partículas** (flag `0x4000`, `FUN_001bd8e0`): cada emissor à vista solta partículas conforme a taxa dele, com posição e
direção sorteadas, em blocos de uma lista comum (64 blocos de 256). A tarefa "updateParticles" (`FUN_0018bf70`,
prioridade 15) avança o relógio, tira as que venceram e devolve os blocos. O C é o de `decomp/src`;
[`particles.cpp`](particles.cpp) só lê e imprime o estado. O teste compara partículas, blocos, grupos, tipos, emissores
e rastros, em casos inventados e em sete savestates com emissores. Provisório:

- os emissores da fase vêm do caso, porque a carga dela não foi portada;
- a partida atrasada (idade maior que zero em `FUN_0018b7e0`) e o método de término de um emissor não foram comparados:
  nada do que foi portado os usa.

**Desenho das partículas:** a tarefa "drawParticles" (`FUN_0018a9f8`, prioridade 65, de desenho) monta, nesta ordem, os
pacotes dos raios e rastros (`FUN_0018f598`), dos brilhos (`FUN_0018cfc0`), das partículas do mundo e dos 16 espaços
(`FUN_00190418`), das linhas (`FUN_0018ef40`) e das distorções (`FUN_0018c4b8`). Tudo é o C de `decomp/src`;
[`particle_draw.cpp`](particle_draw.cpp) lê o caso e imprime o estado. O teste compara cada pacote byte a byte, em 32
casos inventados e em dez savestates, e exige que cada instrução alcançável da tarefa rode (as outras estão listadas,
com o motivo, em `UNREACHABLE` de [`port_particle_draw.py`](../../tests/port_particle_draw.py)).

- **Nos savestates** há raios, rastros, espaços e distorções em andamento, mas nenhum brilho nem linha: esses dois só foram
  comparados em casos inventados. O emulador trocou neles a proporção da imagem dentro de `FUN_00190418`; o teste repõe a
  do executável.
- **Ponteiros no pacote:** as tags de DMA que apontam para partículas, tipos, rastros e o programa da VU1 levam endereços
  do PC. O teste os troca pelos do original antes de comparar; o renderizador terá de segui-los.
- **Provisório:** o pacote não chega ao GS; o `vu.lmp`, as texturas, os deslocamentos das distorções (`FUN_0018aa18`), os
  raios e as linhas vêm do caso, porque quem os cria não foi portado.
- **Correções para o PC**, com diff zero: `FUN_0018f598` dividia por zero com um rastro de duração 0; `FUN_0018cfc0`
  dividia por zero, e convertia para inteiro um número grande demais, com um brilho no plano da câmera.

**Sprites do chão:** a tarefa "drawFloorSprites" (`FUN_0014be00`, prioridade 28, de desenho) faz crescer as ondas,
divide o mapa de 30 x 30 blocos ao meio até achar os que estão à vista e monta um pacote com uma referência para cada um. Com
46 sprites ou mais sumindo, apaga aos poucos um do bloco que mais os tem. É o C de `decomp/src`, sem nenhuma correção;
[`floor.cpp`](floor.cpp) lê o caso e imprime o estado. O teste compara o pacote byte a byte em 24 casos inventados, nos
quadros mistos e nos savestates com sprites (até 139), e exige que cada instrução alcançável rode
([`port_floor.py`](../../tests/port_floor.py)).

- **Só comparado em casos inventados:** as ondas e o sumiço. Nenhum savestate tem ondas nem sprite marcado para sumir, e
  `FUN_0014b9a0`, que cria os sprites, nunca os marca.
- **Provisório:** o pacote não chega ao GS; os blocos, as ondas, os valores do registrador ZBUF, a textura e o programa da
  VU1 vêm do caso. As tags de DMA que apontam para os blocos levam endereços do PC, como nas partículas.

**Mapa da fase:** a tarefa "gameDrawAutoMap" (`FUN_00160408`, prioridade 80, de desenho) revela as células em volta dos
jogadores, lê o botão do mapa (que troca o tamanho e, com o direcional direito, amplia), leva escala e posição aos poucos
até as escolhidas, procura os inimigos por perto e monta os pacotes das setas, das marcas e do mapa. É o C de `decomp/src`;
[`automap.cpp`](automap.cpp) lê o caso e imprime o estado. O teste compara pacotes, células, sons e variáveis em 72 casos
inventados, nos quadros mistos e nos savestates, e exige que cada instrução alcançável rode
([`port_automap.py`](../../tests/port_automap.py)).

- **Provisório:** o pacote não chega ao GS; células, marcas, texturas e o programa da VU1 vêm do caso, porque a carga da fase
  não foi portada. Os sons do botão entram na tabela `D_00696A10`, mas quem a toca não foi portado.
- **Script da fase:** uma marca pode depender de uma pergunta ao script (`FUN_00171d90`). A resposta é falsa nos dois lados.
  Nos 105 savestates examinados, nenhuma marca depende do script nem de uma variável.
- **Controles 2 e 3:** com um jogador neles, a tarefa lê além dos dois controles. Os casos não passam por isso; o port não trata.
- **Correções para o PC**, com diff zero: `FUN_0015f950` e `FUN_00179158` passavam os `float` em outra ordem a
  `FUN_00177ac8`, `FUN_00178f48` e `FUN_001afa90`; `FUN_0015f950` passa ponteiro onde `FUN_00182890` recebe a struct por
  valor. Cerca de 30 outros arquivos chamam `FUN_00182890` assim: corrigir quando forem portados.

**Pausa e o resto da "gameMiscSync"** (`FUN_0015ec98`, prioridade 1, de lógica): abre e fecha a pausa com Start, abre a
segunda tela com Select, põe o segundo jogador no lugar do parceiro, lê os códigos secretos, dispara o vídeo pedido, conta
até salvar o ponto de controle e mostra a tela de depuração. É o C de `decomp/src`; [`misc_sync.cpp`](misc_sync.cpp) lê o
caso e imprime o estado, e [`misc_state.cpp`](misc_state.cpp) tem as globais e os textos. O teste
([`port_misc_sync.py`](../../tests/port_misc_sync.py)) tem 97 casos só dela, exige que cada instrução alcançável rode e a
inclui nos quadros mistos e nos savestates.

- **Provisório:** só registram a chamada, com o mesmo nome dos dois lados: o player Flash da pausa, a segunda tela
  (`FUN_001a6068`), salvar e recarregar o ponto de controle, a volta ao menu, a troca de herói (`FUN_00149230`), calar os
  sons (`FUN_001a5210`) e juntar a memória livre (`FUN_0017c618`). Os itens e níveis que os códigos dão são o código do jogo,
  com o banco de dados falso dos dois lados.
- **Memória do console:** a tela de depuração mostra endereços e tamanhos do console. No PC, os números vêm do caso.
- **Cenas:** já numa cena, a lista não roda tarefas de lógica; os casos começam a cena no meio do passo.
- **Correção para o PC**, com diff zero: `FUN_00119820` usava `unsigned long`, que tem 64 bits no console e 32 no PC.

**Caminhos** ("pathFinding", `FUN_001960e8`, prioridade 1005, de lógica): atende um pedido da fila por quadro e anda com até
15 buscas (A* na grade da fase, em células de 24 unidades) enquanto sobra tempo no quadro; ao terminar, manda o personagem
andar pelos pontos (método 6). É o C de `decomp/src`, com os pedidos (`FUN_00196028`, a um ponto, e `FUN_00196070`, a outro
personagem) e a criação do sistema; [`pathfinding.cpp`](pathfinding.cpp) tem as fronteiras. O teste
([`port_paths.py`](../../tests/port_paths.py), comando `caminhos`) tem 101 casos inventados, exige que cada instrução
alcançável rode e repete os pedidos sobre a grade dos savestates locais.

- **Nativo:** os nós da busca ficam num bloco comum, não na memória rápida copiada por DMA; as três contas em `double`
  (raiz, soma e conversão para inteiro) arredondam para o mais próximo, como as do console, e são comparadas com elas.
- **Provisório:** ninguém pede caminhos no quadro do jogo, porque a lógica dos personagens não foi portada. O relógio
  (`FUN_0031c7c0`) anda um tanto fixo por leitura, como no teste: falta ligá-lo ao do PC. O "ator nenhum" (`D_006C7400`), que
  recebe a ordem quando o dono do pedido morreu na fila, tem só os valores que a busca lê.
- **Só com pedidos do teste:** nenhum dos 105 savestates tem um pedido em andamento, e o teste recusa um que tenha.
- **Correções para o PC**, com diff zero: ordem dos `float` em `FUN_00194b60`, `FUN_00194848` e `FUN_001938f0`; struct
  devolvida em `FUN_00194848` e `FUN_001942c0`; retorno perdido em `FUN_001926a8` e `func_0017CB50`; a faixa de endereços do
  console em `FUN_0025a200`, que no PC recusava os objetos.

**Rotas** ("plotroute", `FUN_00117188`, prioridade 1000, de lógica): atende outra fila de pedidos (`FUN_001b6ee0`), que ficou
**sem uso no jogo**. No executável inteiro, só `FUN_001bd5b8` grava o fim da fila, e grava zero; nos 105 savestates ela está
vazia e nunca foi usada. A tarefa é o C de `decomp/src` e está no quadro; os casos põem pedidos cancelados, que ela só pula.

- **Não portado, por ser código morto:** a busca (`FUN_001b6540`) e os quatro filtros (`func_001B6B90`, `FUN_001b6be0`,
  `FUN_001b6cc8`, `FUN_001b6dc8`). Se alguém os chamar, o programa para com um aviso.
- **Raios pelo cenário** (`FUN_001bc918`, `FUN_001bc138`): os filtros os usam, mas a lógica dos personagens também, e lá eles
  valem. Ao portá-los: `min.s`/`max.s` sem `#ifdef __mips__` em `FUN_001bc138` e `FUN_001457f8`, e quem chama passa ponteiro
  onde a definição recebe a struct por valor.
- **Correção para o PC**, com diff zero: `FUN_001b6ee0` lia o contador 0 do console direto da memória (`frame_timer` no PC;
  o valor vem do caso, falta ligá-lo ao relógio).

**Escolha de personagem** ("characterSelectRunTask", `FUN_00110150`, prioridade 900, de desenho): na primeira vez abre o filme
Flash da tela (`FUN_0032fcb8`) e, em todo quadro, gira o personagem de cada jogador com o analógico. É o C de `decomp/src`;
[`character_select.cpp`](character_select.cpp) tem as globais. Abrir o filme é conferido no quadro inteiro; o giro, também em
300 casos só dele (comando `escolha`, [`port_character_select.py`](../../tests/port_character_select.py)).

- **Provisório:** o player Flash (`FUN_0032f710`) só registra a chamada, como na pausa. Montar e encerrar a tela
  (`FUN_0010f098`, `FUN_00110808`) não são desta tarefa e não foram portados; quem desenha os personagens é a "flashPlayerDraw".
- **Menu principal:** `FUN_0032fcb8` também abre o filme dele (modo 0), com um texto rolante (`FUN_001183e8`) que não foi
  portado: se alguém o pedir, o programa para com um aviso.
- **Correção para o PC**, com diff zero: `FUN_0032fcb8` passava o `float` em outra ordem a `FUN_001a43f8`.

**Filmes Flash** ("flashPlayerDraw", `FUN_0032fc70`, prioridade 1010, de desenho): desenha o filme aberto (formas, textos,
botões e sprites, com máscaras e cores), o texto rolante dos créditos e, por cima, os personagens: o retrato da pausa
(`FUN_001a6b40`) ou os oito da escolha (`FUN_0010f958`), com acessório, brilho e capa. É o C de `decomp/src`;
[`flash_draw.cpp`](flash_draw.cpp) tem as globais, as tabelas de métodos e o que é nativo. A memória de um filme vem do caso em
blocos, com o endereço que tinham no console ([`console_memory.cpp`](console_memory.cpp)): ponteiro que o caso não entregou
derruba o programa ao ser lido, em vez de dar outro valor.

O teste ([`port_flash_draw.py`](../../tests/port_flash_draw.py)) compara os pacotes byte a byte e, no fim de cada quadro, os
blocos do filme, em nove savestates com filme na tela (menu, pausa e escolha) e em 120 casos inventados
([`port_flash_cases.py`](../../tests/port_flash_cases.py)), e exige que cada instrução alcançável rode (as outras estão
listadas, com o motivo). As conversões de 64 bits da libgcc (`FUN_00344a48`, `FUN_00344878`) têm teste próprio (comando
`conversoes`).

- **Provisório, só registra a chamada:** a simulação da capa (`FUN_00319dd0`, na VU0), então a malha dela não se mexe; desenhar
  os modelos (do renderizador).
- **Provisório, vem do caso:** a matriz do herói que veste a capa (`FUN_00259510`).
- **Param com aviso:** a forma em transição (classe `0x3C7CA8`) e a classe `0x3C7FC0`, que nenhum savestate usa.
- **Não coberto:** o objeto `0x800` do savestate `0068`, que o teste não lê.
- **Correções para o PC**, com diff zero: ordem de `int` e `float`, struct por valor e argumento omitido em várias; máscara de 64
  bits lida como 32 em `FUN_00180e30` (o grupo 31 depende dos bits altos); e `FUN_00141618`, em que a saída pode ser a própria
  entrada.
- **Para as próximas partes:** mais de 30 arquivos ainda declaram `FUN_0018c218` (brilho) com ponteiro onde a definição recebe a
  struct por valor; corrigir cada um ao portá-lo.

**Troca de quadro dos filmes** (`FUN_00332418`, primeira parte da "flashPlayerRun"): põe, muda e tira os objetos de um quadro e roda
os scripts dele (contas, textos, variáveis, propriedades, saltos, caminhos como `/a/b` e `_level1`, comandos ao jogo). A
"flashPlayerDraw" já a usa. É o C de `decomp/src`; [`flash_frame.cpp`](flash_frame.cpp) tem as constantes e a memória que o
player pede, e [`libc.cpp`](libc.cpp), a leitura e a escrita de números.

O teste ([`test_port_flash.py`](../../tests/test_port_flash.py)) chama quadros avulsos, um depois do outro na mesma memória, e
compara o resultado, as chamadas ao resto do jogo e tudo o que mudou: em 25 filmes inventados
([`port_flash_scripts.py`](../../tests/port_flash_scripts.py)), que têm de executar cada instrução alcançável, e nos filmes dos
savestates. O comando `textos` compara a leitura e a escrita de números.

- **Provisório:** as tabelas de frases do jogo são falsas no teste.
- **Param com aviso:** criar o banco de dados do jogo (`FUN_0015e4c0`), que o jogo faz na partida.
- **`sprintf` do console:** o `%f` e o `%g` dele fazem contas em `double` que deixam erro nas últimas casas, e no `%g` as seis casas
  são as depois da vírgula; um script pode guardar esse texto e fazer contas com ele, e por isso `written` repete a rotina.
- **Laço sem fim, do original:** pedir o quadro 0 (ou um texto vazio, que é o que dá um comando sem resposta) trava a
  `FUN_00332028`. O teste desfaz essas chamadas nos dois lados.
- **Correções para o PC**, com diff zero: conversão de `float` fora do limite e divisão por zero (`EE_INT`, `EE_DIV`), `long` de 64
  bits em `FUN_00327ac8`, retorno omitido em `FUN_0031c6a0` e argumentos omitidos em `FUN_00340050`.

**Comandos GET e UNICODE dos filmes** (`FUN_00335898`, com 26 pedidos, e `FUN_00338008`, com 4): preenchem as variáveis e os textos
de uma tela com o estado do jogo (heróis, poderes, melhorias, missões, opções, jogos salvos) e com as frases dos menus. São o C de
`decomp/src`; [`flash_commands.cpp`](flash_commands.cpp) tem as constantes e as globais.

- **Teste:** 20 filmes inventados ([`port_flash_commands.py`](../../tests/port_flash_commands.py)) pedem cada comando, um por quadro,
  com o estado do jogo sorteado, e têm de executar cada instrução alcançável. As globais vão como blocos de memória
  (`add_console_global`), e o que muda nelas também é comparado.
- **Provisório:** o banco de dados do jogo (`D_003F7540`: fases, itens, experiência por nível) responde com valores inventados, iguais
  nos dois lados. A carga dele não foi portada.
- **Sem herói escolhido** (número -1), `GAME_DATA`, `CHEATS` e `STATS` leem antes das tabelas de heróis, e o port não repete o que o
  console tem ali.
- **Correções para o PC**, com diff zero: retorno perdido em `FUN_001105a0`, `FUN_00171a88` e `FUN_001abd20`, retorno de um byte em
  `FUN_001aa6a8` e `long` de 64 bits em `FUN_001198b0`.

**Comandos dos filmes que mexem no jogo** (`FUN_00338800`, `FUN_00339b40` e `FUN_0033af58`): escolher e tirar heróis, comprar e
combinar melhorias, controles, avisos e pedidos ao memory card, criar, carregar e apagar jogos, vibração, pular de fase. O
`CHAR_VIEW` põe um herói na tela de escolha: modelo, textura, pose, acessório e a capa, com a malha inicial.

- **Teste:** 20 filmes inventados, com o estado mudado antes de cada comando, e 16 sobre dois savestates da tela de escolha (só
  neste computador), com os pacotes de heróis que estão neles e os arquivos renomeados para o que o jogo pede. Os dois exigem que
  cada instrução alcançável rode.
- **Provisório:** o memory card (`FUN_0031c4c0`) só registra o pedido e, no teste, dá respostas inventadas, iguais nos dois lados.
  Carregar, gravar e apagar são tarefas que o comando só agenda: o corpo delas não foi portado. A simulação da capa
  (`FUN_00319dd0`) só registra a chamada.
- **Tabelas em sequência:** com quatro heróis no segundo lado, o jogo escreve uma casa além das tabelas da tela de escolha. No port,
  elas ficam juntas em [`flash_commands.cpp`](flash_commands.cpp), como no console.
- **Não coberto:** `NEXT_TEAM` depois da segunda formação, que no original lê outra tabela como texto e estraga a pilha.
- **Correções para o PC**, com diff zero: argumentos omitidos em `FUN_00110320`, `asm` com efeito em `FUN_0017d9b0` e a vibração
  sem jogador em `FUN_00189fa8`, que no console escreve antes da tabela.

**Os outros três comandos dos filmes**: SET (`FUN_00337a30`), que muda uma opção (volume, brilho, legendas, número de
jogadores); CHEAT (`FUN_00337e00`), as trapaças; e os de O a U (`FUN_00339ff0`): tocar som e cena, encaixar uma melhoria, gastar
pontos em um poder, rolar um texto, começar um jogo. São o C de `decomp/src`; [`flash_settings.cpp`](flash_settings.cpp) tem as
constantes, as globais e as fronteiras. Com eles, os oito comandos dos filmes estão no port.

- **Teste:** 16 filmes inventados, com o estado mudado antes de cada comando, que têm de executar cada instrução alcançável
  (`test_settings`).
- **Provisório, só registra a chamada:** o volume dos sons e da música (`FUN_001a2f00`, `FUN_001a1cb8`), as falas dos heróis
  (`FUN_001a0ed0`), o vídeo (`FUN_0031c540` a `FUN_0031c658`), o parceiro que entra e sai (`FUN_001e3708`) e a parte do herói que
  recupera vida e energia (`FUN_00382778`). Fora do teste, um ator do port ainda não tem essa parte (método 42): `SLOT_BOOST`,
  `USE_CREDIT` e as trapaças de nível dependem dela.
- **Nativo:** a leitura de número (`atof`, `FUN_00376c80`) e a conversão de `double` para `float` (`FUN_00345798`).
- **Correções para o PC**, com diff zero: a cor de `SET TEXT_COLOR` tem 64 bits e era passada em 32; retorno perdido em
  `FUN_001c0230`; divisão por zero em `FUN_0033e9e8`; e três leituras do endereço nulo, que no console valem zero e no PC derrubariam o
  jogo: `SET PLAYERS` sem herói em campo, como no menu inicial (`FUN_00188fc8`), e frase sem tradução (`FUN_001485d0`,
  `FUN_001486b0`).

**Abrir e soltar um filme** (`FUN_0032eee0`, `FUN_0032f128`): lê o arquivo SWF do disco e monta formas, imagens, fontes, textos, botões,
sprites e quadros; depois devolve toda a memória. É o C de `decomp/src`; [`flash_load.cpp`](flash_load.cpp) tem as globais e a
memória que o leitor pede, e [`flash_classes.cpp`](flash_classes.cpp), as oito tabelas de métodos dos objetos de um filme.

- **Nativo:** a triangulação das formas ([`triangulate.cpp`](triangulate.cpp), no lugar da `FUN_00344540`, a biblioteca de Narkhede e
  Manocha): os mesmos triângulos, na mesma ordem, inclusive os sorteios. O comando `triangulos` a compara sozinha. Quando os
  contornos se cruzam e estouram as tabelas, o original avisa e segue com lixo; o port para.
- **Teste** (comando `abre`): os 37 filmes do disco, só neste computador (os seis maiores abrem e saem; os outros também rodam quadros,
  em vários níveis), e filmes inventados ([`port_flash_files.py`](../../tests/port_flash_files.py)), inclusive arquivos estragados,
  que têm de executar cada instrução alcançável. Tudo o que muda na memória é comparado. As contas em `double` do original são
  feitas em Python para andar mais rápido ([`soft_doubles.py`](../../tests/soft_doubles.py)), e `test_doubles` as confere com as do jogo.
- **Provisório, só registra a chamada:** preparar e soltar uma textura (`FUN_001aed90`, `FUN_001b3560`). A memória livre
  (`FUN_0017b418`), que só vai para uma mensagem, é zero.
- **Param com aviso:** desenhar a forma em transição e o texto fixo, que nenhum filme do jogo usa.

**A tarefa "flashPlayerRun"** (`FUN_0032fb58`, em [`flash_run.cpp`](flash_run.cpp)): lê os controles, entrega a tecla do quadro aos
filmes abertos, avança cada um no ritmo dele e, quando um script pede para sair, fecha a tela e começa a próxima. Tudo é o C de
`decomp/src`; no `flash_run.cpp` ficam só as globais e os textos.

- **Testes:** `test_task`, em `tests/test_port_flash.py`: 12 filmes inventados, abertos e soltos pelo próprio jogo, com teclas,
  sequências de botões, pausa e saída de cada tela (cerca de 1.500 chamadas por caso, com toda a memória comparada). Todas as
  instruções rodam, menos as listadas com o motivo em `UNREACHABLE` (`tests/port_flash_run.py`). No quadro inteiro
  (`tests/test_port_game.py`), ela roda nos casos inventados e em todos os savestates.
- **Só no `test_task`:** fechar uma tela. Os filmes montados à mão do quadro inteiro não têm a memória que o fechamento solta.
- **Diferença de propósito:** pedir a posição de um sprite fora da tela lê o endereço 0x48 no console; no PC a resposta é 0
  (`FUN_00332e40`, `#ifndef __mips__`).
- **Param com aviso:** a tarefa do menu principal (`FUN_0014fa38`), que só entra e sai da lista.
- **Arredondamento:** o console corta as contas em `float` e o compilador do PC, ao calcular antes uma conta entre constantes,
  arredondava. Por isso todo o C de `decomp/src` é compilado com `-frounding-math`, e o corte vale também para a x87, usada na
  conversão de inteiro sem sinal para `float`. O contrário também existe: `1.0f / 255.0f` já vinha
  arredondado do compilador do console, e essas contas levam `EE_CONST`
  ([`ee_float.h`](../../decomp/include/ee_float.h)).
- **Correções para o PC**, com diff zero: `long` de 64 bits em `FUN_00326948` e `FUN_0033d288`; argumento omitido em `FUN_0033f790`,
  `FUN_0039fc10` e nos quatro métodos vazios `FUN_00329b48` a `FUN_00329be8`; divisão em `FUN_0032ead8`; e leituras do endereço nulo em
  `FUN_0033c108`, `FUN_0033dea0` e `FUN_0032f128` (script com a pilha vazia que manda soltar um nível).

**Modelos próprios** (flag `0x800`, `FUN_001b9ac8`): na primeira vez, o objeto procura modelo, material e animação pelo
nome nos pacotes carregados; depois, abre ou divide uma das 64 animações (com um tempo sorteado), escolhe a luz conforme
as flags (as duas luzes mais próximas, a ambiente, uma cor própria ou a da fase com a sombra do chão) e monta o pacote.
Tudo isso é o C de `decomp/src`; [`models.cpp`](models.cpp) tem as fronteiras.

- **Onde o port corta:** em `FUN_00176ec0`, que lê do disco um pacote (`.lmp`) que não está na memória. A procura nos
  carregados (`FUN_00176f38`, `FUN_00175c30`) é do jogo e fica. O original grava 0 pelo ponteiro nulo quando o pacote não
  existe; a versão nativa só devolve nulo.
- **Só comparado em casos inventados:** nenhum dos dez savestates locais tem um objeto `0x800` nem uma animação dessas em
  uso; dos outros 105, um tem (0068), e o teste ainda não o lê. O teste exige que cada ramo rode no original, e recusa um savestate que tenha um deles.
- **Animação** (`FUN_001072f8`): anda um passo por quadro desenhado, recomeça, para ou some, marca os eventos e sorteia e
  toca os sons. Tocar (`FUN_001a3750`) só registra volume, nota e atraso. O cenário usa uma animação por modelo, sem
  deslocamento: a mistura de várias, o deslocamento e o giro (flags `0x800` e `0x4000`), que são dos personagens, não foram
  comparados em `FUN_001072f8`. Antes de ligá-los: cinco arquivos passam o `float` de `FUN_001072f8` em outra posição (`FUN_0011f938`, `FUN_00120580`, `FUN_001c8be8`,
  `FUN_002f7788`) ou omitem argumentos (`FUN_00106c80`).
- **Provisório:** o pacote do disco vem do caso e não entra na tabela dos carregados.
- Um objeto cujo modelo não existe lê o endereço 0 no console e derrubaria o port; o caso não foi tratado.

**Pose** (`FUN_00105950`): escolhe um buffer da fila de reuso, lê as chaves compactadas de cada camada (`FUN_00105130`), mistura
até sete camadas e calcula a matriz de cada osso. A leitura e a mistura são o C de `decomp/src`; os dois microprogramas da VU0
(`0x10` e `0x20`) estão refeitos em [`pose.cpp`](pose.cpp), na mesma ordem de contas.

- O teste a compara no quadro, pelos modelos do cenário, e sozinha (`game_tool pose`): com os personagens dos dez savestates e
  em casos inventados, que cobrem máscaras de ossos, giro nulo, falta de buffer e uma camada tomando as chaves de outra.
- A referência é o microprograma do ELF, interpretado ([`tests/vu0.py`](../../tests/vu0.py)). Recalculadas assim, 37 das 39 poses
  de savestate conferidas repetem bit a bit o que o PCSX2 tinha gravado; nas outras duas, três números diferem em 1 unidade.
- Quem pede a pose já soltou o buffer anterior; sem isso, o próprio original grava por um ponteiro nulo.
- Correções para o PC, com diff zero: `FUN_00105130` copiava o tempo por um `asm` que some no PC; `FUN_00104db8` não devolvia
  o ângulo; `FUN_00105950` tinha `min.s` e `max.s` sem guarda e, com 64 ossos, normalizava um a mais, fora do vetor; ela e
  `FUN_00142bb0` dividiam por zero com o giro nulo.

Correções para o PC, todas com diff zero: `FUN_001736a8`, `FUN_00173e90` e `FUN_001bd1c0` recebem a posição por valor e
quem chama passa ponteiro; `FUN_001736a8` tinha `max.s` e `min.s` sem guarda e dividia por zero com a luz no próprio
ponto; `FUN_001b9ac8` declarava com 32 bits um argumento de 64 de `FUN_0017d720` (`FUN_0017da88` e `FUN_00180560`, fora do
port, têm o mesmo erro); `FUN_00104eb8` omitia o argumento de `FUN_00105130`; `FUN_001072f8` tinha o `min.s` sem guarda; `FUN_001b5ec0` passava os
`float` a `FUN_001b5360` em outra ordem (o mesmo em `FUN_001b5610`, `FUN_001b6210` e `FUN_001b74e0`, fora do port).

Em [`globals.cpp`](globals.cpp), sete globais estavam zeradas e têm outro valor inicial no executável; uma delas, a cor do
céu (`D_003F7758`), mudava o que o renderizador vai ler.

Correções para o PC (partículas): `FUN_0018b7e0` tinha o `min.s` sem guarda; `FUN_001916d0` passava o `float` em outra posição e
dividia por zero na direção nula; `FUN_001bd8e0` passa ponteiro onde a definição recebe a struct por valor (o mesmo em
`FUN_00264c30`, ainda fora do port); `FUN_001c5090` não repassava o `float` a `FUN_001623d8`, que dividia por zero com
a câmera na vertical.

Correções em `decomp/src`, todas com diff zero: `FUN_001bb878` chamava `FUN_001072f8` com o `float` numa posição
diferente da definição; `FUN_001bb550` e `FUN_001bb270` recebem vetores por valor e quem chama passa ponteiro, o que
no i386 só funciona com a variante `#ifndef __mips__`.

## Luz da fase

A tarefa "transformSceneLight" (`FUN_00172488`, prioridade 12) leva a direção da luz da fase, e a direção intermediária
do brilho, para o espaço da câmera do quadro. É o C de `decomp/src`, no quadro do `game_tool`, comparado em casos inventados e
nos savestates. Com a direção nula, ela dividia por zero no PC.

## Câmera

`camera_tool` roda a tarefa "camera" (`FUN_0015f5f8`, prioridade 11): segue os heróis dentro dos caminhos da fase,
faz as transições e os tremores das cenas e monta as matrizes de projeção e os planos de recorte. O C vem de
`decomp/src`, e roda sozinha em `camera_tool`, com heróis falsos, ou no quadro do `game_tool`. São nativos: a matemática da libm do console ([`math.cpp`](math.cpp): `sqrtf`, `acosf`, `atan2f` e
`powf`, conferidas bit a bit), o `stricmp` e o desligamento da vibração (`FUN_0031c8c8`, assembly no original).

```
python tools/build_port.py camera_tool
local-data/build/port/camera_tool.exe selftest           # parada, seguindo um herói e pausada
python -m unittest tests.test_port_camera                # contra o código original
```

O teste compara a matemática em 6000 valores e, quadro a quadro, todas as globais da câmera e a estrutura dela, em
casos aleatórios de cada modo e a partir de savestates locais.

Pendências:

- **Heróis:** do herói, a câmera lê a posição (`+0x38`, por `FUN_00388870`), a altura (`+0xC`, por `func_00388888`),
  o ângulo (`+4`) e as flags (`+0x50`). No `game_tool` os objetos têm esses campos no mesmo lugar e usam os dois
  métodos do jogo; `camera_tool` continua com atores próprios.
- **Caminhos:** vêm do caso, porque a carga da fase não foi portada ([`camera.hpp`](camera.hpp)).
- **Câmera livre** (modos 8 a 10, de depuração): lê um controle nulo até no console; só registra a chamada. O texto
  de um modo (`FUN_0015f3a0`) e o escurecimento (`FUN_001b0ac8`) também.
- **Só o modo 1 nos savestates:** as cenas e transições (modos 2 a 7 e 11) só foram comparadas em casos inventados.
- **Tela larga:** os savestates locais têm o patch do emulador, que troca a proporção em `FUN_001bbe20` (0,4667 por
  0,6222); o teste usa a do jogo. É o ponto a mudar para o port ter 16:9.

**Cuidados que valem para o resto do port:** três coisas do C de `decomp/src` compilam sem aviso e dão resultado
errado no PC, porque no console funcionam por acaso do registrador ou do endereço:

- assembly sem a guarda `__mips__`, apagado pelo `host_check.h` (`FUN_00109dc0`, corrigido);
- ordem de parâmetros diferente entre a definição e quem chama, que no EE não importa entre inteiro e `float`
  (`FUN_00142038` e `FUN_001420d0`, corrigidos);
- leitura além do fim de um vetor, que cai na global seguinte (`D_003FABE8[2]` é `D_003FABF0`): em
  [`globals.cpp`](globals.cpp) as duas são mantidas vizinhas, como `D_006BC8F0` e `D_006BC8F8`, ou `D_005ECA50` e
  `D_005ECAC0` (a repetição dos botões ocupa o lugar dos controles 2 e 3).

## Água

A tarefa "runwater" (`FUN_001bb850`) tem quatro funções. Três vêm de `decomp/src`: `FUN_001bb850`,
`FUN_001b8988` e `FUN_00162de0`. A quarta, `FUN_00100000`, é assembly à mão (MMI) e foi reescrita em
[`water.cpp`](water.cpp), sem emular os registradores: uma grade de 32 x 32 alturas e velocidades de 16 bits, em
que cada ponto é puxado para a média dos 8 vizinhos, perde 1/128 da velocidade por passo e fica parado onde a
máscara diz que não há água.

```
python tools/build_port.py water_tool
local-data/build/port/water_tool.exe selftest            # a tarefa inteira: pausa, gotas, bordas, desligamento
python -m unittest tests.test_port_water                 # FUN_00100000 contra o código original
```

O teste executa as instruções da `FUN_00100000` lidas do `SLUS_213.04` local e exige o mesmo resultado, bit a
bit, em grades aleatórias (inclusive nos valores que saturam). Sem o executável, confere só o resumo gravado.

Pendências:

- Nenhuma no desenho (ver "Água" em cenário). A imagem foi conferida em 28/12/2026 com a tela de 9 savestates (e1l2, e2l2,
  e2l4, e2l6, e6l4 e e10l5), e a `FUN_001b9260`, com os objetos de água deles, escreve o mesmo que o original.

**Gotas (`FUN_001b8988`):** com [`ee_float.hpp`](ee_float.hpp) ligado, iguais ao original em 300 casos aleatórios. Com o
arredondamento do PC, a altura de algum ponto muda em 0,1% a 0,5% das combinações de força e raio, mas em nenhuma das
cinco conferidas do jogo (o valor inicial e as dos savestates).

## Script

A tarefa "Script" (`FUN_00171f18`, prioridade 125) é o agendador dos scripts de fase: 22 vagas, cada uma com um
script, o número da função, o tempo em quadros e uma espera. A cada quadro sem pausa, quem tem espera 2 ou mais
desce 1; quem tem 0 ou 1 roda, e o retorno vira a nova espera (-1 encerra). Se alguém terminou, as vagas são
compactadas. O RTTI do jogo dá os nomes: `LevelScriptThreads`, um `ThreadSystem<LevelScriptFunction, 22>`.

As 35 funções vêm de `decomp/src` sem alterações. As 4 do runtime são nativas, em
[`cxx_runtime.cpp`](cxx_runtime.cpp): `atexit`, os dois construtores de RTTI do g++ 2.9x e o método virtual puro.

```
python tools/build_port.py script_tool
local-data/build/port/script_tool.exe selftest           # registro, pausa, espera, término, destruição
python -m unittest tests.test_port_script                # contra o código original
```

O teste executa o código original do `SLUS_213.04` local (`tests/ee_interp.py`) e compara, com os mesmos casos e
os mesmos retornos de script: as vagas a cada quadro, as listas dos heaps a cada `free`, os destrutores, o RTTI e
as vtables. Os casos são aleatórios e, havendo savestates locais, também partem do estado real do jogo. Sem o
executável, roda só o selftest.

Pendências:

- **Interpretador de scripts:** não faz parte do fechamento, porque só é alcançado pelo objeto do script em tempo
  de execução. É o AMX (linguagem Small/Pawn). Das 12 funções que faltavam, restam `FUN_0019cd88` e
  `FUN_00325d98`; depois vêm as funções do jogo que os scripts chamam, ainda não medidas. Nos testes ele é um
  script falso, e um script que inicia outro no meio do quadro não foi testado.
- **Hipóteses:** a identificação dos construtores de RTTI e do método virtual puro, pela forma do código. A
  vtable dos nós de RTTI fica nula: só `typeid` e `dynamic_cast` a usam, e nada do que foi portado os chama.
- O `free` trabalha sobre os heaps do jogo; a alocação ainda não foi portada.

## Objetos

Três tarefas por quadro: "gameSetObjectVis" (`FUN_00160310`, prioridade 0) guarda a posição dos jogadores;
"runObjects" (`FUN_00183a58`, 10) destrói os objetos marcados, descarta os distantes quando há pouca memória e
atualiza três listas (todo quadro, a cada 15 e a cada 60); "drawObjects" (`func_001831D8`, 21) divide o mapa de
120 x 120 células, corta o que está fora da câmera, ordena e manda desenhar, com os transparentes no fim.

As 35 funções vêm de `decomp/src` sem alterações. São nativas, em [`libc.cpp`](libc.cpp), o `memset` e o `qsort`:
este segue o da newlib porque a ordem dos empates decide a ordem de desenho. [`ee_float.hpp`](ee_float.hpp) faz o
`float` do PC cortar em direção ao zero, como o do console.

```
python tools/build_port.py objects_tool
local-data/build/port/objects_tool.exe selftest          # listas, remoção no meio do laço, corte e ordem
python -m unittest tests.test_port_objects               # contra o código original
```

O teste executa o código original e compara, quadro a quadro, as chamadas aos objetos, a fila de desenho, as
posições, o tremor de câmera, a vibração e as listas, em casos aleatórios e a partir de savestates locais.

Pendências:

- **Os objetos são falsos:** atualizar, destruir e desenhar são métodos de cada classe do jogo, ainda não ligados.
  Aqui eles só registram a chamada. Criar objetos e pôr nas listas também fica fora.
- **Float (hipótese):** o interpretador do teste corta o resultado exato. O somador do console tem poucos bits de
  guarda e pode diferir no último bit; não foi medido em hardware.
- O tremor de câmera em andamento foi comparado em casos inventados e em dois savestates.
