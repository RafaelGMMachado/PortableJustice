# port/

Port nativo para PC, construído sobre o código de `decomp/src` (usado sem alterações) mais camadas de
plataforma. Nada daqui entra no build do decomp: o `decomp/` continua dando o SHA-256 da referência.

| Pasta | Conteúdo previsto |
|---|---|
| `game/` | cola entre o código decompilado e o port (ponto de entrada, laço principal, substituições de funções do SDK) |
| `platform/` | janela, tempo, threads, memória (o equivalente ao kernel/SDK do PS2) |
| `graphics/` | camada GS/GIF/VIF/VU1 ou renderizador novo (o jogo envia pacotes GIF e microcódigo VU1) |
| `audio/` | mistura e saída de som |
| `video/` | vídeos Bink |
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
| [`input/`](input/README.md) | buffer do `scePad` (digital/analógico/DualShock 2 com pressão), teclado e XInput -> pad, tabela de mapeamento em arquivo (`pad_default.cfg`, proposta) | entrada ao vivo no `game_tool`, vibração no controle, multitap, remapeamento em tempo de execução |
| [`game/`](game/README.md) | água: a tarefa "runwater" inteira, com o C de `decomp/src` e a `FUN_00100000` reescrita; script: o agendador (tarefa "Script") e o `free` do jogo, só com C de `decomp/src`; objetos: as três tarefas por quadro, com objetos falsos; controles e o fim de cada passo de lógica; câmera: a tarefa inteira, no quadro do jogo e numa ferramenta própria; cenário: o percurso do mapa, o pacote de cada objeto, as superfícies de água, as luzes pulsantes, os emissores de partículas, os modelos próprios (com a animação e a pose), a altura do terreno e o céu; a luz da fase; partículas: a emissão e a tarefa por passo | ligação com o resto do jogo, desenho da água, interpretador de scripts, os outros subsistemas |
| [`audio/`](audio/README.md) | misturador das vozes, músicas e som dos vídeos, e a saída do Windows | |
| [`video/`](video/README.md) | decodificador dos vídeos Bink | |
| [`textures/`](textures/README.md) | pacotes de texturas da comunidade: extrair, trocar, ligar e ordenar | o fundo da tela de carregamento |
| `saves/` | importador de saves do PCSX2 (`import_tool`): lê o cartão `.ps2` ou outra pasta e grava no espaço escolhido, com cópia de segurança | o caminho contrário, do port para o cartão |
| `app/` | o jogo inteiro: `game.exe`, montado por `tools/game_image/build.py --app` | desempenho em alguns lugares |

### Jogar

Abra `local-data/build/game-app/game.exe` com dois cliques, ou sem argumentos. Na primeira vez ele cria `configuracao.txt` ao lado do programa, com
tela cheia, tamanho e lugar da janela, escala, proporção, nitidez, quadros por segundo, V-Sync, rastro, ondas de calor, iluminação extra, volume das falas, botões mostrados, de quem é o controle quando só há um, idioma, pasta do disco, controles e pasta dos saves, cada um explicado no próprio arquivo.

- As opções do port ficam nos menus do próprio jogo (`app/menus.cpp` e `app/options.cpp`), na pausa e na tela inicial. "Options" junta as do jogo com as do port, em seções: "Graphics" (brilho, modo da tela, proporção, resolução, quadros por segundo, V-Sync, nitidez, rastro, ondas de calor, iluminação extra e "Texture Packs"), "Sound" (música, efeitos e falas), "Gameplay" (divisão da experiência, números de dano, "Cheats", só na pausa, e, com a história terminada, "Level Select"), "Controls" ("Change Buttons", com as teclas do personagem e as dos menus, os botões mostrados, "One Controller" e a vibração), "Achievements", "Language", "PSP Extras" e "Xbox Movies". As do jogo mudam pelos comandos que o filme do menu mandaria (`flash_command_set`), de cinco em cinco, e continuam guardadas no save. "Quit to Windows" fecha o programa. Ao sair de "Options" ele grava `configuracao.txt` e `controles.cfg` ao lado do programa. Com as trapaças ligadas, a pausa usa a linha do "Quit to Windows" para elas; ele continua na tela inicial.
- Esc volta num menu e pausa fora dele. Se o arquivo de controles usar o Esc, vale o que está lá.
- As teclas do personagem são separadas das dos menus. O arquivo de controles tem as seções `[personagens]` e `[menus]`; linhas fora delas valem para os dois. O herói, os poderes, a câmera e o mapa leem um controle próprio (`app/hero_pads.cpp`; a lista dos arquivos é `HERO`, em `tools/game_image/build.py`), e o resto do jogo lê o de sempre.
- Os botões que o jogo mostra (nos textos, na roda dos poderes e nos menus) viram as teclas do arquivo de controles ou os botões de Xbox ou de PlayStation, na hora, conforme o que o jogador 1 usou por último, ou quem abriu o menu (`app/buttons.cpp`). Os textos e a roda mostram as teclas do personagem; os menus, as dos menus. `botoes = teclado`, `xbox`, `playstation` ou `ps2` fixa um deles. PROVISÓRIO: as palavras START e SELECT, escritas em alguns avisos, continuam como no PS2.
- Alt+Enter ou F11 troca entre tela cheia e janela. A tela cheia é uma janela sem borda do tamanho da tela ("Borderless"); não há modo exclusivo, que não mostraria a imagem mais cedo.
- Ao fechar, o jogo guarda em `configuracao.txt` o tamanho e o lugar da janela, se mudaram (`janela` e `posicao`), e se ela estava maximizada (`janela = 1280x720 maximizada`). Se a tela em que ela estava não existe mais, o Windows escolhe o lugar.
- "Voice Volume" (`falas`) abaixa só as falas do jogo: as reações dos heróis e as dos scripts tocam todas na fila do meio do mixer, e nada mais toca nela. O volume dos efeitos do jogo continua valendo por cima. Nas cenas em vídeo a fala já vem misturada, e nada muda.
- "Motion Trail" (`rastro`) desliga a mistura com o quadro anterior, em `display_copy_to_screen`; "Heat Haze" (`calor`), as ondas de `FUN_0018c4b8`. O jogo continua fazendo as contas dele: na memória só muda a opacidade no pacote que copia a imagem. Os brilhos não têm opção: `FUN_0018cfc0` desenha também os orbes que se pegam, e não há uma entrada só para o brilho.
- "Enhanced Lighting" (`iluminacao`, `--light 1`) não existe no original e vem desligada: o que brilha na tela clareia o que está perto. Só durante o jogo, com a cor de 8 bits; ver "Iluminação extra" em [`graphics/README.md`](graphics/README.md).
- Os arquivos do disco e o mapa de controles são procurados na pasta do programa e nas de cima.
- As mensagens vão para `jogo.log`, ao lado do programa. Um erro também aparece numa caixa.
- Com argumentos, nada disso vale: `game.exe ESTADO|- [opções]`, com `-` para o jogo desde o começo e `--full 1` para a tela cheia. `game.exe --help` lista as opções.
- `--levels "1800:e5l1"` pede uma fase num quadro, para testes. Parta do jogo desde o começo: a partir de um savestate os avisos saem sem texto.

- Dois avisos do PS2 sobre o cartão de memória não aparecem (`app/card_notices.c`): "Reading the memory card", que segurava a abertura por 2 segundos, e "Auto-Save System", na primeira gravação.

### Dois jogadores

O segundo entra apertando Start durante a fase, como no console, e assume o parceiro. Na tela de escolha dos heróis cada um tem o seu cursor. Sai em "Remove Human Player 2", na pausa. Os dois usam a mesma configuração de botões.

- Com dois controles, o primeiro é do jogador 1, junto com o teclado, e o segundo, do 2. Com um só, ele é do jogador 1; em "One Controller" (`controle_unico = jogador2`) passa ao 2, e o 1 fica no teclado. Quem já joga com um controle fica com ele (`input/players.cpp`).
- Se cai o controle de quem está jogando, o jogo para com o aviso do console, até ele voltar. O jogador 1 também continua se apertar qualquer tecla; se jogava no teclado, não há aviso.
- Xbox e compatíveis são lidos pelo XInput. DualShock 4 e DualSense, por USB ou Bluetooth, direto por HID (`input/playstation.cpp` e `playstation_sources.cpp`), com vibração e sem biblioteca nova. **Provisório**: foi escrito pela descrição pública do formato e testado com relatórios montados à mão, nunca com um aparelho. `pad_tool controllers` mostra o que o PC vê.
- Programas como o DS4Windows mostram o mesmo controle duas vezes, como de Xbox e de PlayStation. Havendo um de Xbox, o de PlayStation só vale depois de um aperto que o outro não repetiu.
- Ficam de fora: o adaptador sem fio do DualShock 4, controles de outras marcas que não são de Xbox, o painel de toque, a luz e os gatilhos do DualSense.
- Com um jogador só, o companheiro escreve os comandos dele no controle da segunda porta; os heróis leem esse mesmo, e não o aparelho (`app/hero_pads.cpp`).
- Sem janela, `--pad2 ROTEIRO` dá botões ao segundo jogador, e `-` num passo (`600:-`) tira o controle.

### Pacote para outro PC

`python tools/package.py` monta em `local-data/pacote/PortableJustice` uma pasta que roda sozinha: o programa, o importador de saves, os controles padrão, as instruções e os arquivos do disco (`--no-disc` deixa estes de fora; com eles, o pacote não é para distribuir). Repetir atualiza os programas e mantém a configuração, os controles e os saves que já estão lá.

Os saves ficam na pasta `saves`, ao lado do programa. Versões anteriores podiam usar Jogos Salvos: se `saves` está vazia, o jogo copia para ela o que houver lá, sem apagar (`saves/old_saves.hpp`). A linha `saves =` de `configuracao.txt` escolhe outra. O importador segue a mesma regra e não grava com o jogo aberto.

### Pacotes de texturas

Cada pasta dentro de `textures`, ao lado do programa ou na pasta de dados, é um pacote que troca imagens do jogo por outras, de qualquer tamanho. Em "Options", "Graphics", "Texture Packs" liga, desliga e põe em ordem (linha `texturas =` de `configuracao.txt`), e `game.exe --extract PASTA` grava as do jogo com o nome que o pacote usa. O guia de quem faz pacotes é o [README da pasta](textures/README.md).

- Sem nenhum pacote a imagem é a mesma, byte a byte, em 120 imagens de 5 estados (escalas 1 e 2), e 300 quadros levam 2,22 s, contra 2,20 s antes: dentro da variação entre as medidas. Com 126 imagens trocadas, de quatro vezes o tamanho, 2,27 s.

### Idiomas

O disco americano traz os textos também em espanhol, alemão, francês e italiano, e o jogo nunca os oferece. `idioma =` em `configuracao.txt`, ou "Language" em "Options", escolhe um; vale a partir da próxima vez.

- Ao abrir, `lumpInLanguage` (`app/psp.cpp`) põe os textos do idioma no lugar dos ingleses em `GAMETEXT.LMP` e `CHARTEXT.LMP`, na memória. Trocar o idioma no próprio jogo (`D_003F7380`) não serve: o que não tem tradução aparece como "NF:Spanish:gs62", e um save em fase sem nome traduzido, como danificado.
- A tradução é a oficial, com as falhas dela: perto de metade dos menus e avisos novos só existe em inglês, a descrição dos poderes não tem francês nem italiano, e alguns nomes de botão encostam no seguinte. As vozes e as páginas do port ficam em inglês.
- O português do Brasil não está no disco: ver "Traduções que o disco não traz".

### Escolha livre de heróis e de fases

Só com a história terminada, ou seja, no Continued Play (o jogo não abre um save terminado; a marca dele, `won`, passa para o jogo novo). Antes disso nada muda. Fica em `app/free_play.c` e `app/free_heroes.c`.

- As fases de dupla fixa passam a abrir a tela de escolha onde a história trocava de dupla, com a frase "Select Heroes", do próprio jogo. A dupla vai para a primeira equipe do save (`D_004BFEC0`) e vale até a próxima escolha.
- As escolhas que o jogo já tinha aceitam todos os heróis liberados. Nos desafios e na `PSPE11` (que é de voo) continuam as proibições. O episódio 7 e a E11L3, também de voo, mantêm a dupla fixa.
- Na pausa, "Options", "Gameplay", a última linha é "Level Select": a lista de fases, aberta na atual; os lados andam de cinco em cinco. A troca é a do próprio jogo (`FUN_003303e8`), e o save continua dali.
- Escolhida uma fase no meio de um episódio com equipes (6, 8 e 9), a dupla vale para todas as equipes dele, que ainda não foram montadas.
- O salto usa a marca do jogo para "não foi terminando a fase" (`D_003F75C8`), que as conquistas olham.
- `tests/test_port_free_play.py` joga tudo isso, mais o save recarregado.

### O que só existe na versão de PSP

Opcional: com o disco dela, na linha `psp =` de `configuracao.txt` ou em `--psp=ISO` (`--extras`, nos testes), entram no jogo a Supergirl, a Canário Negro, três fases no meio da história e quatro desafios. Sem ele, nada muda.

- Em "Options", "PSP Extras" abre a janela de escolher a imagem, confere e grava `psp =`; vale a partir da próxima vez. Com ele, a linha só diz que os extras já estão no jogo.
- `app/psp.cpp` converte tudo ao abrir, na memória e em até quatro threads (pouco menos de um segundo a mais). Dos pacotes das heroínas: modelos, capa, sombra e texturas. Animações e sons já são iguais nas duas versões. A imagem é lida direto (`openExtras`, em `app/disc.cpp`).
- O programa e as telas de PS2 já conheciam as duas (números 13 e 14): retrato, nome, preço de 95 escudos e lugar no save. As telas só as mostravam no PSP; `openShelves` troca essa comparação em `STATS.LMP` e `CHAR_SEL.LMP`, também na memória.
- Um save em que uma delas está em campo, ou que está numa fase do PSP, aberto sem o disco dele, para com um aviso. Se só foram compradas, o save abre normalmente, e a tela mostra os 13 de sempre.
- Sem o disco, as três fases do PSP entram na tabela de nomes como "Needs the PSP disc" (`nameExtras`): sem nome, o jogo mostrava o save como danificado.
- O grito da Canário Negro são cem cópias da tela por quadro, uma sobre a outra (a onda de calor, `FUN_0018c4b8`). Na conta de 16 bits do console cada uma escurece um pouco, e em volta dele ficava preto. Na cor de 8 bits as ondas não perdem mais nada, e cada ponto da tela recebe no máximo duas: todas juntas borravam o fundo (`port/app/ripples.c`). Com `--fine 0` sai como no console.
- A Supergirl flutua na escolha de personagem: é a animação de descanso dela no disco (`idleb.anm`).
- As fases: `PSPE1` (depois da E1L6), `PSPE5` (depois da E5L2), `PSPE11` (depois da E11L3) e `EBONUS1` a `4`. Mudam as malhas do cenário, o registro e a paleta das texturas; objetos e scripts já são iguais. Os reflexos e a música vêm da fase do PS2 ao lado. A colmeia do PSP (`PSPE2L5A` e `B`) fica de fora: é a E2L5 dividida em duas.
- O PSP guarda os cantos das malhas sem a parte quebrada (239 onde o PS2 tem 240), e entre duas peças aparecia um risco do fundo. `joined` leva cada canto, se preciso, uma unidade para fora, até encostar no da peça vizinha; na E1L2, que está nos dois discos, os eixos movidos conferem com o PS2 em mais de 85% dos casos.
- Para a história passar por elas, a E1L6, a E5L2 e a E11L3 usam o script do PSP. Ele pergunta `isPlatformPSP`, que o jogo do PS2 não tem; a resposta, "sim", entra no lugar da chamada. As linhas novas de `GAMEDATA.LMP` e `GAMETEXT.LMP` vêm do PSP. O save guarda o nome da fase, e não a linha, então os antigos continuam valendo.
- Os desafios ficam em "Extras", na linha "Challenge Missions", apagada até haver um save com a história terminada, como no PSP (lá ela fica na tela inicial, onde aqui está "Quit to Windows"). A página já existia no menu do PS2; o comando que os começa, não: está em `app/challenges.c`. Num desafio nada é gravado sozinho, para não ir por cima do save da história, e "Restart Episode" recomeça o próprio desafio.
- **Provisório**: nos desafios valem os heróis do save aberto; sem nenhum aberto, todos entram liberados e no nível 20, com os pontos por gastar. Não sabemos como o PSP faz.
- A `PSPE11` é toda no ar e proíbe oito heróis; o console só guarda quatro, e um herói que não voa derrubava o jogo (`app/banned_heroes.c`).
- Não converte modelos com a sombra dividida em partes (inimigos).
- `tests/test_port_psp.py` e `tests/test_port_psp_levels.py` usam o disco de `JLH_PSP`: a imagem, nos testes com o jogo, ou a pasta que tem `PSP_GAME`, nos do conversor, que também usam arquivos inventados.

### Os vídeos da versão de Xbox

Opcional: com o disco dela, na linha `xbox =` de `configuracao.txt`, em `--xbox=ISO` ou em "Options", "Xbox Movies" (`--movies`, nos testes), os vídeos saem de lá. São os mesmos 60, quadro a quadro, com 360 linhas em vez de 336 e o dobro dos dados. Nada mais do disco é usado, e sem ele nada muda.

- `openMovies` (`app/disc.cpp`) lê a imagem (XDVDFS, só a parte do jogo ou o disco inteiro) ou a pasta que tem `res`, e troca de lugar os `.BIK` da lista do disco. Os sons dos menus continuam os do PS2.
- Os vídeos são lidos um quadro por vez (`discReader`): o maior do Xbox tem 168 MB.
- A tela do Xbox tem 480 linhas e a daqui, 448: 360 viram 336, no mesmo lugar.
- 48 deles têm seis faixas de som, uma por caixa: frente, trás, graves e centro. `BinkMovie::mix` faz delas duas. A ordem e os pesos vêm da comparação com a faixa estéreo dos mesmos vídeos no PS2 (mínimos quadrados, em quatro cenas). O som delas começa 9586 amostras antes (0,2 s), com a mesma imagem; aqui ele espera, para ficar como no PS2.
- `tests/test_port_video.py`, `test_port_wide_movies.py` e `test_port_controls.py` usam o disco de `JLH_XBOX`; `test_port_launcher.py`, imagens inventadas (`tests/xbox_disc.py`).

### Trapaças

"Options", "Gameplay", "Cheats", na pausa, mostra e muda as onze do próprio jogo. Só saem por ali: os códigos do original (setas com L1 preso, na pausa) estão desligados, e a função que os lia (`FUN_001113a8`) é vazia no programa (`app/menus.cpp`). O menu de trapaças de quem fez o jogo, que ficou nos arquivos dele, também não abre: os comandos (`FUN_00337e00`) são vazios, e a marca que o mostra (`FUN_0019a390`) é sempre zero. Quem as liga é a função dele (`FUN_001115d8`), e a página lê a marca dele (`0x4C0120`), que o save não guarda. Cinco ligam e desligam. As outras seis dão algo que fica no save e pedem para confirmar duas vezes; "250 Shields" dá 20 no original, e "36 Boosts" é a que os guias chamam de 25, mas o jogo dá seis de cada um dos seis tipos.

### Conquistas

São 47, de `port/achievements/achievements.json`. Quem as libera são as próprias funções do jogo: `app/achievement_hooks.cpp` entra na frente de 31 delas (a troca de fase, a compra na loja, o ponto gasto num poder, a cena que vem depois da última luta...), chama a original, que fica no programa com o nome `game_ENDEREÇO` (`HOOKS`, em `tools/game_image/build.py`), e vê o que aconteceu. Nada é vigiado de quadro em quadro. Fase alcançada por um save carregado ou por "Restart Episode" não conta.

- `app/achievements.cpp` guarda as que saíram em `conquistas.json`, na pasta de dados (um arquivo que não dá para ler fica ao lado, como `conquistas.json.estragado`), e avisa o RecompLauncher pela biblioteca de `third_party/recomp-achievements`. Sem ele nada muda: na próxima vez em que o jogo abrir por ele, as que já saíram vão como antigas, e ele guarda cada uma uma vez só.
- `app/achievements_draw.cpp` desenha o aviso, que não aparece se o launcher disser que mostra o dele, e o quadro de "Options", "Achievements".
- `python tools/achievements.py` refaz, da lista e dos ícones de `port/achievements/icons`, `app/achievements_list.cpp` e `port/achievements/recomplauncher.json`, que é a lista no formato do site. Um ícone com o nome do evento vale só para aquela conquista.
- O campo `rule` é a regra do RetroAchievements, sobre a memória. O jogo não a usa: `tests/test_port_achievements.py` a confere nas mesmas partidas (`--rules`), e as duas têm de concordar. As funções são mais rigorosas em três casos, todos nos testes: save carregado ou episódio recomeçado, objeto pego e largado antes das portas da `e3l4`, e fase dos dois Lanternas Verdes recomeçada ou abandonada.
- As de combate vêm da função que tira a vida de alguém (`FUN_00163408`): em volta dela, a função de cada poder diz qual está em uso, e o fogo lembra quem o acendeu. Vale também a derrota feita pelo parceiro; com trapaça, não. As que somam de uma partida para outra (`count`) ficam em `conquistas.json`, na chave `contagens`, e a página mostra quanto falta.
- Com trapaça nada é liberado nem contado. Desligada, as conquistas voltam na fase seguinte ou nesta recomeçada; as que dão algo que o save guarda (escudos, reforços, poderes, heróis, roupas e cenas) bloqueiam aquele save para sempre. A marca são os últimos quatro bytes dele, que o jogo deixa vazios, escrita e lida junto com os heróis e a loja (`FUN_001ad3a8` e `FUN_001ad4c0`): passa para o Continued Play, e só um jogo novo a tira. Um save em que se trapaceou antes disto, ou no console, não tem a marca.
- Quatro são de uma fase só: civis do parque (`e2l2`), The Key antes dos painéis (`e3l5`), reator durante a luta (`e5l4`) e um minuto e meio na `e10l5`, pelo relógio do próprio jogo. As funções são as que o script da fase chama.
- `tests/test_port_achievement_fights.py` testa estas treze: usa os poderes com os botões, em inimigos da fase postos em volta do herói, e confere que outro golpe, trapaça ou inimigos a menos não liberam nada. Quatro fases saem dos savestates do RetroAchievements na primeira vez e ficam em `local-data/build/fights`. Estas não têm `rule`.
- Falta "Dupla Imbatível": o planejamento não diz qual dupla nem qual desafio.

### RecompLauncher

`recomplauncher.json`, na raiz, segue o [guia dele](https://github.com/elripalda/RecompLauncher/blob/main/docs/DEVELOPERS.md): o jogador escolhe a imagem do disco (.iso), que é lida direto, sem extrair, e as opções da tela aparecem na página do jogo. O launcher abre `game --game ISO --data PASTA`:

- `--game` aceita a imagem ou a pasta com os arquivos do disco, no lugar da linha `jogo =`.
- `--data`, ou a variável `RECOMPLAUNCHER_DATA`, junta numa pasta tudo o que o jogo grava: configuração, controles, saves, conquistas e `jogo.log`. Sem ela, tudo continua ao lado do programa.
- Com `RECOMPLAUNCHER=1` os erros não abrem uma caixa: vão para `jogo.log`, e os códigos de saída 20 (cópia errada) e 21 (configuração errada) têm a explicação em `recomplauncher.json`.

`python tools/package.py --release 1.0.0` monta o `.zip` de uma versão, com `recomplauncher.json` e sem nada do disco. Uma opção nova em `settings.hpp` entra também em `recomplauncher.json` (`tests/test_port_launcher.py` confere).

### Traduções que o disco não traz

`port/languages/portugues.txt` tem os textos em português do Brasil. Escolhe-se como os outros idiomas: "Language" em "Options", `idioma = portugues`, ou a página do jogo no RecompLauncher. Sem escolher, é tudo em inglês, como antes.

- Cada `.txt` da pasta `languages`, ao lado do programa (no repositório, `port/languages`), entra na lista, e o nome do arquivo é o valor de `idioma`. Para outra língua, copie o arquivo e traduza a terceira coluna: ele é o único lugar a mexer. Só o RecompLauncher precisa de mais uma linha, em `recomplauncher.json`.
- É UTF-8, uma linha por texto: tabela, chave e texto, separados por TAB. `idioma` é o nome na lista, e `letras`, as letras acentuadas que os textos podem usar. As marcas (`$...(...)`, `%s`, `\n`) e os espaços das pontas ficam como estão. O que faltar fica em inglês. Com um erro no arquivo o jogo não abre e diz a linha.
- A tabela `port` tem os textos do próprio port (opções, avisos e conquistas); a chave é o texto em inglês (`ours`, em `app/translation.cpp`).
- `useLanguage` (`app/disc.cpp`) faz a troca ao abrir, na memória. As letras que as três fontes não têm são montadas com as partes das outras (o til do ñ, o circunflexo do â, a cedilha do ç), no lugar das que a língua não usa; as dos nomes nos créditos ficam. Só as do Latin-1, com os acentos que a fonte já tem.
- O "rank" da lista de poderes está escrito no filme da tela, e não nas tabelas: só é trocado se a tradução dele (`gs206`) tiver cinco letras, como "grau ".
- Ficam em inglês: vozes, créditos, textos que só o disco de PSP traz, nomes escritos em figuras e o nome das conquistas no RecompLauncher. As mensagens de erro do programa já eram em português.
- `tests/test_port_translation.py` confere o arquivo com o disco (chaves, marcas, tamanho contra o alemão) e joga em português. `JLH_TRANSLATION` escolhe outro arquivo. Sem janela, `--language portugues`, e antes dele `--languages PASTA` para outra pasta.
- Glossário: boost = reforço; slot = encaixar (num poder) ou espaço (de save); rank = grau; level = nível; health = vida; checkpoint = ponto de controle; shields = escudos; Watchtower = Torre de Vigia; Hall of Justice = Sala de Justiça; Queen Bee = Abelha Rainha; The Key = o Chave; Killer Frost = Nevasca; Doomsday = Apocalypse; Parademon = Parademônio; Nth Metal = Metal Enésimo; Speed Force = Aceleração; The Dark Knight (poder) = Cavaleiro Sombrio.

### Velocidade do jogo e quadros por segundo

A lógica do jogo anda em passos de 1/60 de segundo, separados do desenho (`FUN_00116ec0`). Na janela, cada quadro faz os passos que o relógio real pede (`app/pace.hpp`): um PC que não chega a 60 quadros por segundo desenha menos, e o jogo continua na velocidade certa.

- Até 4 passos por quadro. Abaixo de 15 quadros por segundo o jogo fica lento.
- Um atraso de 15 passos ou mais (carregar uma fase, arrastar a janela) não é recuperado.
- O modo de 30 quadros do console (`FUN_00148108`) não é usado na janela: ele existia para o mesmo fim.
- O que o jogo conta por quadro desenhado, e não por passo, ainda segue os quadros: clarões da tela, rastro do quadro anterior e a manutenção dos sons.
- Sem janela a lógica escolhe como no console; `--steps N` fixa os passos por quadro, para testes. Com `--play`, `--rate` e `--vsync` são as opções de quadros por segundo.
- Numa tela acima de 62 Hz a janela mostra mais de 60 imagens por segundo (`quadros = auto`, ou "Frame Rate" em "Options", "Graphics"; `60` desliga; 120, 144, 240 e `livre` são outros limites). A lógica continua em 60 passos: a thread do desenho (`app/gs_thread.cpp`) guarda os comandos dos dois últimos quadros e desenha o mais novo outra vez a cada imagem da tela, com as peças no meio do caminho entre os dois.
  - `app/between.cpp` acha o par de cada peça pela geometria e mistura as matrizes, os vértices dos panos e os lugares dos pacotes 2D. Texturas e cores são as do quadro novo. Peça sem par, ou que andou demais, fica no lugar novo; se um quarto do cenário pula, é corte de câmera e nada é misturado.
  - É uma aproximação nossa, não do console: o meio do caminho é em linha reta. Rastro e clarões que usam o quadro anterior seguem as imagens, e não os passos.
  - A imagem não fica mais atrasada do que em 60: antes a janela mostrava o quadro anterior ao recém-desenhado.
  - `vsync = sim` espera a tela: um limite maior que o dela vale o dela. Com `nao`, o ritmo é do relógio e a imagem aparece na hora, inteira ou cortada.
    Medido na cena 0, janela de 1280x720 em escala 4, tela de 100 Hz: 98 a 100 imagens por segundo com V-Sync em qualquer limite acima de 60; sem ele, 118 (120), 140 (144) e 215 (240 e livre, onde o PC chega). Sempre 59,4 passos por segundo. A imagem aparece 26,5 ms depois do passo com V-Sync, como antes, e 21 sem ele.
  - Cada imagem custa um desenho inteiro. Se a placa ou o processador não acompanha a tela, saem menos imagens, na mesma velocidade de jogo.
  - As chamadas à placa ficam numa thread própria (`graphics/queued_backend.cpp`), para a do desenho não esperar o driver. No máximo uma imagem espera nessa fila.
  - A placa quase não devolve imagens durante o jogo: o escurecimento da tela não invade mais a profundidade, e um alvo que começa
    limpo por inteiro não busca o que havia ali.
  - O programa de pixel do GS decide tudo a cada ponto. `graphics/d3d11_backend.cpp` compila, em segundo plano, uma cópia para cada estado que o jogo usa; até ela ficar pronta vale o programa geral, com a mesma imagem (`--fixed never|always` força um dos dois, para testes).
  - A textura é lida uma vez pelo conteúdo, com tudo o que já se usou dela, mesmo quando o jogo a manda para outro endereço a cada quadro (`Gs::texture`).
  - Sem janela, `--between 0.5,1` desenha cada quadro nessas partes do caminho, para testes.

Cada ferramenta compila com `python tools/build_port.py [ee_tool|fs_tool|pad_tool|gs_replay|vu1_tool|water_tool|script_tool|objects_tool|game_tool|camera_tool|audio_tool|video_tool]` (sem argumento: todas) e tem testes em
`tests/test_port_*.py` (`python -m unittest discover -s tests`). Para o replay gráfico, na raiz do repositório:

```
python tools/build_port.py gs_replay
python tools/gs_replay.py "local-data/gs-dumps/<dump>.gs.xz"
python tools/gs_report.py local-data/gs-dumps local-data/sessoes    # página port x PCSX2 (com regiões) em local-data/build/gs-report/
```

O port é de 32 bits (i386) primeiro (ver [`PORTABILITY.md`](../docs/PORTABILITY.md)).

A ordem do port por subsistema segue o [`CLOSURE.md`](../docs/progress/CLOSURE.md) (`decomp/tools/closure.py`).

## Situação por subsistema (27/12/2026)

| Subsistema | Funções em C | Só pelas chamadas diretas (bytes) | Situação no port |
|---|---:|---:|---|
| água | 100% | 100% | pronta: simulação e desenho no quadro do jogo; imagem conferida com a do original em 9 savestates de 6 fases |
| script (agendador) | 100% | 100% | pronto |
| objetos | 100% | 100% | as três tarefas prontas; faltam os métodos dos objetos |
| câmera | 100% | 100% | tarefa igual ao original, no quadro do jogo; faltam os caminhos da fase |
| entrada | 79,9% | 91,7% | controles prontos; o resto do laço principal não |
| partículas, áudio, HUD, save, render, frontend, personagem, sincronia, carga de fase | 83 a 85% | 72 a 91% | "updateParticles", "drawParticles", "drawFloorSprites", "gameDrawAutoMap", "gameMiscSync", "pathFinding", "plotroute", "characterSelectRunTask", "flashPlayerRun", "flashPlayerDraw", "transformSceneLight", "HUD Run" e "HUD Draw" prontas, as duas da HUD com janelas falsas |

Os percentuais vêm do [`CLOSURE.md`](../docs/progress/CLOSURE.md): a primeira coluna conta também o que é alcançado por
ponteiro (uma aproximação por excesso), a segunda só o que é chamado diretamente.

**Fronteiras do port.** Estes números já param nas funções que o port reescreve: memory card, som, vídeo, controle,
leitura de arquivos, alocador, quadro e cache de texturas, e o que faltava da biblioteca AMX. A lista, com papel e
evidência, está em [`replaced.tsv`](../docs/progress/replaced.tsv). Cuidados ao reescrever:

- alocador: o heap geral zera o bloco, os pools não; encolher um bloco não muda o endereço;
- leitura: o fim chega por um ponteiro de aviso, em outro quadro; `FUN_00176878` depende disso;
- vídeo: fechar grava `D_003F72B4` = 10, lida pelo HUD e pelo motor;
- desenho (ainda fora da lista): partículas e mundo gastam o sorteio global `D_003F7278`, usado pela jogabilidade.

**Flash.** Os menus usam um player SWF: `FUN_0032e748` é o laço de tags. O carregador de recursos o chama, e ele
alcança quase todo o jogo por ponteiros. No port, o player já abre, roda, desenha e solta os
filmes com o C do jogo (ver [`game/`](game/README.md)).

**Argumentos e retornos omitidos.** Um C que casa no PS2 pode dar errado no PC: se ele omite um argumento ou um
`return`, o registrador do MIPS ainda tem o valor certo, e a pilha do i386 não. Foi o caso de `FUN_0017c7e8`,
`FUN_0019d150` e `FUN_00171f48`, corrigidas sem perder o casamento. Em 14/12 as chamadas diretas foram comparadas
com as definições e com o código original: objetos, câmera e a base comum estão corrigidos, e cerca de 330 arquivos
de outros subsistemas ainda têm algo a corrigir ou conferir. Antes de portar um subsistema, repita a comparação.
A correção é no C, não no port.
