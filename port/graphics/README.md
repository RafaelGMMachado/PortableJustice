# port/graphics: replay de dumps do GS

Primeiro pedaço do port: lê um dump do GS do PCSX2, executa os pacotes GIF e grava a imagem que estaria na tela no último VSync. Só o lado GS; VIF1 e VU1 não entram (ver [`GRAPHICS_RESEARCH.md`](../../docs/port/GRAPHICS_RESEARCH.md)).

Os dumps e as imagens geradas contêm assets do jogo: ficam em `local-data/` e **nunca vão para o git**.

## Compilar e rodar

Requisitos: Windows com D3D11 (WARP, já incluído no sistema), Python 3.11+ e `zig` 0.17 no PATH. Nada para instalar além disso. Na raiz do repositório:

```
python tools/build_port.py
python tools/gs_replay.py "local-data/gs-dumps/<dump>.gs.xz" -o local-data/build/gs-replay/menu.ppm
python tools/gs_compare.py "local-data/gs-dumps/<dump>.gs.xz" --diff local-data/build/gs-replay/menu_diff.png
python tools/gs_report.py local-data/gs-dumps local-data/sessoes
```

- `build_port.py` gera `local-data/build/port/gs_replay.exe` (`zig c++`, alvo `x86-windows-gnu`, C++20). O `gs_replay.py` já compila sozinho; `--exe` usa um binário pronto.
- `gs_replay.py`: `-o` aceita `.ppm` ou `.png` (o comparador lê PPM); o relatório JSON sai ao lado, com a porcentagem de cada VSync. Outras opções: `--frames` (guarda um PPM por VSync e o do começo), `--size LxA` (no tamanho do buffer a saída é a cópia dele, sem reamostrar), `--base PALAVRAS` (lê outro buffer em vez do de `DISPFB`), `--clear-display` (zera antes o buffer que será exibido), `--weave` (experimento, desligado por padrão: tece o buffer exibido com o do outro campo antes de esticar; melhora imagens paradas e piora as que se mexem, ver GRAPHICS_RESEARCH.md 6.5), `--hardware` (GPU em vez do WARP).
- `gs_report.py`: roda todos os dumps das pastas (com subpastas) e grava `local-data/build/gs-report/index.html`, com port x PCSX2 lado a lado, diferença, porcentagens, a porcentagem por região da referência (lisa, textura, borda) e o que não é suportado. Também mostra, **só como diagnóstico**, o deslocamento global do port que mais aproxima a referência (|d| ≤ 2 px de saída); a porcentagem oficial nunca o usa.
- `gs_compare.py`: porcentagem de pixels com R, G e B a até ±8 do screenshot embutido no dump. Só com o dump, reproduz e lista cada VSync (ver abaixo); com `<imagem.ppm> <dump>`, compara aquela imagem. `--min 95` sai com código 1 abaixo disso; `--save-reference` grava o screenshot.
- Testes: `python -m unittest tests.test_gs_replay`. Pulam sem `zig`; os de dumps reais pulam sem eles (`JLH_GS_DUMPS`, `local-data/gs-dumps` ou `$ORQ_MAIN_REPO/local-data/gs-dumps`).

## Organização

| Arquivo | Papel |
|---|---|
| `gs_memory.*` | memória local de 4 MiB, endereçamento (CT32/24/16/16S, Z32/24/16/16S, T8, T4), CLUT CSM1 |
| `gs_core.*` | GIF → registradores → vertex kick → lotes de desenho; uploads; sincronização memória ↔ alvo; contadores |
| `gs_backend.hpp` | o que o núcleo pede do renderizador |
| `gs_pictures.hpp` | quem põe outras imagens no lugar das texturas (`port/textures`) |
| `d3d11_backend.*` | D3D11 offscreen. Todo o pipeline de pixel do GS roda no pixel shader, em inteiros, com *rasterizer ordered views* |
| `gs_replay.cpp` | leitura do `.gs` (estado inicial), saída de vídeo, relatório |
| `vu1_interp.*`, `vu1_tool.cpp` | interpretador do VU1 (bloco B) e sua ferramenta de linha de comando (ver "VU1 em C++"); independentes do replay |

A memória do GS é a referência. O backend desenha numa cópia do alvo atual, devolvida à memória antes de qualquer leitura (textura, CLUT, saída) ou escrita (upload) nas mesmas páginas. Por isso framebuffer usado como textura funciona sem caso especial.

## Conferido nos dumps reais (state_version 9, 4194813 bytes de estado)

| Offset no estado | Conteúdo |
|---|---|
| 4 | `PRIM`, `PRMODECONT`, `TEXCLUT`, `SCANMSK`, `TEXA`, `FOGCOL`, `DIMX`, `DTHE`, `COLCLAMP`, `PABE`, `BITBLTBUF`, `TRXDIR`, `TRXPOS`, `TRXREG` (8 bytes cada) |
| 124 e 220 | contextos 1 e 2: `XYOFFSET`, `TEX0`, `TEX1`, `CLAMP`, `MIPTBP1`, `MIPTBP2`, `SCISSOR`, `ALPHA`, `TEST`, `FBA`, `FRAME`, `ZBUF` |
| 316 | `RGBAQ`, `ST`, `UV` do próximo vértice |
| 425 | memória local (4 MiB) |
| 425 + 4 MiB | 4 caminhos GIF (20 bytes cada) e `q` |

O buffer de CLUT não está no estado: é recarregado do `TEX0` dos dois contextos. Outra versão ou outro tamanho de estado é recusado com erro.

Saída de vídeo: `PMODE`, `DISPFB`, `DISPLAY`; com `SMODE2` entrelaçado em modo *frame* (o caso do jogo) o buffer tem metade da altura do `DISPLAY` (224 linhas), esticadas com filtro bilinear até o tamanho do screenshot. O esticamento põe a primeira e a última linha (e coluna) do buffer na primeira e na última da saída e desloca o campo exibido na vertical: −0,05 linha de buffer no campo 0 e −0,4 no campo 1 (campo = byte do pacote VSync; o do screenshot é o oposto do primeiro VSync). **HIPÓTESE medida** (ver "Terceira rodada"): constantes ajustadas na memória do próprio PCSX2 de 20 dumps; não valem para as 17 sessões antigas, cuja referência está deslocada.

## Linhas, cópia local → local e leitura da própria imagem

- **Linhas** (`LINE` e `LINE STRIP`): um pixel por passo do eixo maior, o primeiro ponto desenhado e o último não; cor, Z e coordenadas lineares nesse eixo. Passam pelo mesmo scissor, testes, blend e textura dos triângulos. Linha de comprimento zero não cobre pixel e é contada em `primitivas_descartadas`.
  - FATO (dumps): as linhas do jogo vistas até aqui são `LINE` sem textura, gouraud e com blend, parte com `AA1`.
  - **AA1 em linhas** (com blend e sem textura, as únicas do jogo): cada passo cobre os dois pixels mais próximos da linha; a cobertura (128 × (1 − distância)) entra no lugar do alfa quando ele é 0x80, e o Z não é gravado. PROVISÓRIO: a regra é a do renderizador por software do PCSX2 (`GSRasterizer::DrawEdge`), que se declara aproximado; o PCSX2 por hardware ignora AA1, então não há imagem de referência que a confirme. Em outras primitivas o AA1 continua contado como ignorado.
- **`SCANMSK`**: 2 não desenha as linhas pares e 3 não desenha as ímpares.
  - HIPÓTESE (média; documentação pública lembrada, **não** conferida): a regra do ponto final. Os dumps não permitem conferir pixel a pixel (referência ampliada e de outro momento). `LINE STRIP`, textura, Z e scissor em linhas só têm teste sintético.
- **Textura que alcança uma superfície em outro formato** (o filtro da primeira linha de uma textura no começo da memória dá a volta e cai no quadro): só os texels que vêm da superfície são emendados na placa, sem trazer o quadro inteiro para a memória (`texturas_emendadas`).
- **Linhas amarelas junto ao minimapa** (`e4l4`, `e6l6`): defeito do original, que o jogo do PC corrige em [`app/hud.cpp`](../app/hud.cpp). `FUN_001af5f0` soma um quarto de texel às coordenadas e a última linha de cada imagem da HUD cai na sobra da textura, amarela no fundo das caixas de texto. Nos dumps e no PCSX2 as linhas aparecem.
- **Cópia local → local** (`TRXDIR` = 2): pixel a pixel, na ordem de `TRXPOS.DIR`, entre formatos com o mesmo número de bits.
- **Leitura do que está sendo desenhado:** se uma primitiva amostra o que o lote pendente já desenhou, o lote termina antes dela. Se ela amostra o que ela mesma desenha, vê a imagem anterior a ela (contado em `nao_suportado`; não ocorreu nos dumps). A decisão é por bloco de 256 bytes: o aviso que o `000420` dava era falso (textura não alinhada no fim da memória, que divide uma página com o framebuffer sem dividir bloco).

## Qual quadro é comparado

- FATO: a captura embutida é a tela do **começo** do dump (registradores e memória iniciais), antes de qualquer pacote. Nos dumps cuja memória inicial contém a imagem (20 de 37), o buffer exibido no começo dá 76–93% contra a captura mesmo em cenas em movimento, onde os quadros reproduzidos ficam bem abaixo (`000420`: 90% contra 17–26%; `000737`: 88% contra 44–58%). Nos outros 17 a memória inicial não tem a imagem.
- Logo nenhum VSync do replay é o mesmo instante da captura. VSync 0 e 1 exibem o que foi renderizado antes do dump: 100% dos pixels mudam quando se troca o conteúdo inicial dos buffers de render (coluna `herdado`). É memória gravada pelo PCSX2, não desenho do port.
- **Regra:** usa-se o primeiro VSync com 0% herdado (VSync 2; VSync 1 no `000737`), nunca a melhor porcentagem. `gs_compare.py` e `gs_replay.py` listam todos.
- O deslocamento de meia linha entre campos que a rodada anterior suspeitava existe e foi medido (ver "Terceira rodada"); entra na saída por campo, não por `CSR.FIELD` (que é 0 em todos os 37 dumps).

## Terceira rodada: o que é referência e o que é erro do port (2026-12-09, WARP)

Todas as medidas abaixo são nos 37 dumps (`python tools/gs_report.py local-data/gs-dumps local-data/sessoes`). Tabela por dump, antes e depois, em [`GRAPHICS_RESEARCH.md`](../../docs/port/GRAPHICS_RESEARCH.md#42-terceira-rodada-referência-x-erro-do-port).

**1. O port reproduz a memória do PCSX2.** FATO: nos dumps estáticos com a imagem na memória inicial, o quadro do port do mesmo campo, **sem reamostrar** (640×224), tem 99,4% (`235634`), 99,5% (`235731`) e 99,6% (`235843`) dos pixels a até ±8 da memória do PCSX2 (60–89% idênticos byte a byte). A diferença que sobra é quase toda ±3 (ou ±6) por canal, espalhada pela geometria 3D, sem padrão periódico (não é a matriz de dither); HIPÓTESE (baixa): a memória do PCSX2 vem do alvo ampliado reduzido de volta ao baixar o dump. Nos dinâmicos (`235831`, `001150`, `000946`) o port fica em 87–91% porque a cena mudou entre o começo e o VSync 3.

**2. A reamostragem tem teto.** FATO (20 dumps com imagem na memória inicial; PCSX2 contra PCSX2, sem port): reamostrar a memória 224 → 480 com o modelo anterior (centro de pixel, sem deslocamento) dá 76–93%. Com bilinear **alinhado nas bordas** e o deslocamento por campo acima, dá 94,8% (referência no campo 1) e 94,0% (campo 0) em média, mínimo 92,3%. Hipóteses testadas nessa comparação (média dos 20): centro de pixel 82,1 / 90,4; bicúbico (Catmull-Rom) 94,2 / 93,2 (pior); vizinho mais próximo 72–89 por dump; duplicar cada linha para 448 e depois bilinear 92,1 / 89,5 (pior); deslocamento horizontal de ±0,25 px: −3 a −4 pontos, de ±0,5 px: −9 a −13 (o ótimo é 0). **Mesmo com renderização perfeita, o menu não passa de ~94–95% com esta referência**; o `235843` chega a 93,2% de verdade.

**3. As 17 sessões antigas têm outra referência.** FATO: nos 17 dumps de `20261208 23:00–23:42` (sem imagem na memória inicial) o deslocamento global do port que mais aproxima a referência tem dy ≥ +1 px de saída nos 16 com imagem e dx ≥ +1 em 13 deles ((+1, +1) em 9; o único (0, 0) é o `230006`, preto); nos dumps de `23:56` em diante é (0, 0) em 17 de 20 (as 3 exceções, `000420`, `000432` e `000716`, são cenas que se mexem). HIPÓTESE (média): o PCSX2 estava com outra configuração (ampliação, deslocamento de meio pixel) até esse horário. Por isso o ajuste da saída, calibrado nos 20 novos, **piora** 14 dos 17 antigos (11 em mais de 1 ponto, até 6,3 em `230124`, `230059` e `234002`, onde o VSync 2 é do campo 1, desloca −0,4 linha e a referência já está 1 px acima).

**4. Por região da referência** (menu `230018`): áreas lisas são 68% do quadro e batem 83,8% (a perda concentra-se na superfície da lua: nas últimas 60 linhas 51,9% das áreas lisas divergem; o gradiente ali é baixo mas há textura fina); texturas, 26% do quadro, 43,0%; bordas, 6%, 12,5%. Com o deslocamento global (+1, +1) o menu sobe de 69,2% para 74,5%. Reamostrar a **referência** ao tamanho nativo (224 linhas) e comparar lá dá 68,9%: o tamanho não é a causa no menu (nos dumps bons ajuda: `235634` 92,4 → 94,4; `235731` 92,7 → 94,7; `235843` 93,2 → 96,4). O que falta para ≥ 95% está em "Para fechar o critério" abaixo.

**Para fechar o critério (menu):** (a) regravar o menu com a configuração das sessões novas e com a imagem do buffer exibido presente na memória inicial, para poder medir o port sem reamostragem; (b) para o critério de ±8 a 95% sobre uma captura 640×480, a reamostragem acima tem teto ~94–95%, então o critério precisa ser avaliado em tamanho nativo (referência reduzida, 94,4–96,4% nos três dumps bons) ou discutido com a pessoa — **não foi mudado aqui**; (c) regravar com o renderizador por software resolve os dois e o `AA1`.

## VU1 (4ª rodada)

O replay do GS não cobre VIF1/VU1. Há agora um interpretador do VU1 em Python (`tools/vu1_interp.py`, bloco B) conferido contra savestates do PCSX2 **2.9.131.0** (versão fixada; os `.p2s` usam Zstandard): 404/404 palavras escritas iguais em 1 dos 10 savestates, parcial em 2, nenhuma correspondência verificável nos outros 7; sem dump `.gs` alinhado a nenhum savestate. Detalhes e o que gravar: [`GRAPHICS_RESEARCH.md` 6.2](../../docs/port/GRAPHICS_RESEARCH.md). O port C++ veio na 5ª rodada (abaixo).

## VU1 em C++ (5ª rodada)

`vu1_interp.{hpp,cpp}` é o interpretador do VU1 do bloco B em C++ (mesmas regras do `tools/vu1_interp.py`: pares superior/inferior, latências do FMAC/DIV, flags MAC/status/clip, truncamento, interlock de VF/ACC, XGKICK, limite de passos, erro `Unsupported` com o nome da instrução). Não depende do replay do GS. `vu1_tool.cpp` é a ferramenta de linha de comando (alvo `vu1_tool` do `build_port.py`, i386 com zig; os arquivos `vu1_*.cpp` ficam fora do `gs_replay`):

```
python tools/build_port.py vu1_tool
python tools/vu1_state.py run "local-data/savestates-novos/<savestate>.14.p2s"     # pacotes XGKICK das 32 entradas, em hexadecimal
python tools/vu1_cpp_check.py --savestates local-data/savestates local-data/savestates-novos --tempo 50 --par 14=<dump>.gs.xz
python -m unittest tests.test_vu1_cpp
```

- `tools/vu1_state.py` extrai do `.p2s` (via `p2s_reader`) micromemória, dados, VF/VI/ACC, TOP/ITOP e o pc de entrada num arquivo binário (`VU1S`, formato em `vu1_tool.cpp`) em **pasta temporária** (recusa `local-data/`); o binário contém bytes do jogo e nunca vai para o git. `vu1_tool ESTADO.bin --entries auto|N,N` imprime, por entrada, ciclos, hazards e cada pacote XGKICK (`data` em hexadecimal e `written`, a máscara das palavras que o microcódigo escreveu). Opções: `--dump-state` (VF/VI/ACC/flags/memória final), `--repeat N` (tempo no stderr), `--round-nearest`, `--fused-madd`, `--no-interlock` (as variantes do Python), `--floats` (aritmética de float para teste).
- `vu1_cpp_check.py` compara C++ e Python em tudo (ciclos, hazards, pacotes, memória, registradores) nas 32 entradas de cada savestate e grava `docs/port/vu1_cpp.tsv` (só contagens e um hash da saída; nenhum byte do jogo).
- Corrigido em 23/12, nas duas versões: `MOVE` e `MR32` (0x33C e 0x33D) eram tomados por `NOP`; a instrução inferior recebia o valor que a superior do mesmo par ainda ia gravar; e a superior lia `Q` antes da espera da inferior (`WAITQ`, `DIV`, `RSQRT`). C++ e Python erravam igual, por isso a comparação entre eles não acusava: os casos com valor esperado estão em `SyntheticTests`. O mesmo interpretador roda a VU0 dos testes (`tests/vu0.py`) e refaz 37 de 39 poses gravadas pelo PCSX2 bit a bit.
- Resultado: 14 savestates × 32 entradas, saída idêntica; ver `GRAPHICS_RESEARCH.md` 6.4. **Ainda não está ligado ao replay do GS.**

## Resolução maior

`--scale 2|4|8` (no `gs_replay` e no jogo) dá às superfícies esse múltiplo de pixels em cada direção. Fica todo no `d3d11_backend.cpp`: o resto do GS só vê a resolução do console.

- O primeiro pixel de cada célula usa o mesmo ponto de amostra do console, e é ele que volta para a memória. Por isso toda a suíte sintética passa igual em escala 4 (`LargeReplayTest`).
- Uma superfície usada como textura mantém todos os pixels. Na redução para a metade (o jogo desenha em 1280 x 448 e mostra 640 x 224), a média é dos pixels vizinhos.
- O pontilhado é por pixel, não por célula. Linhas têm a espessura de um pixel do console.
- Onde o jogo tem duas peças quase na mesma profundidade (o cabelo da Mulher-Maravilha e as costas) aparecem furos, que também existem na resolução original: a profundidade tem a precisão do console.
- No jogo, `--picture` grava também `N_grande.ppm`, a imagem mostrada com todos os pixels.
- Na janela, sem `--scale`, a escala sai da altura do monitor e da memória da placa (`scaleForHeight`): 4 em 1080p. Sem janela continua 1.
- Com escala maior que 1, imagens e textos da HUD saem com as linhas dos dois campos (`port_hud_both`, em `port/app/hud.cpp` e `text.c`). É o que o jogo faz a 30 quadros por segundo; a 60 ele mostra só metade das linhas da textura. A posição também é a do modo de 30.
- Nesse caso, e sempre na janela, a origem do desenho fica parada (`FUN_00146e50`, em `port/app/system.cpp`). O console a sobe meia linha a cada campo, porque a TV entrelaçada compensa; na janela a imagem inteira tremia cerca de um pixel na vertical. Sem janela e em escala 1 continua como no console.
- O mesmo vale para os textos em linha ímpar, que o jogo sobe ou desce uma linha a cada campo (o menu inicial tremia), e para o corte de baixo das figuras da HUD (`port_field`).
- Quando cai para 30 quadros por segundo, o jogo usa os dois buffers da tela como um só, de 448 linhas. `Video::shownRegion` acompanha essa troca; antes a janela mostrava só a metade de cima, esticada. A última linha fica de fora: ela mistura o que vem depois do buffer de desenho, e a borda da TV a escondia.
- Na volta aos 60, os dois buffers da tela se expulsavam a cada quadro (`Gs::surface` refazia o primeiro com as 448 linhas que ele já teve), e a imagem ficava para sempre na resolução do console. Agora a altura lembrada não vale quando expulsaria outra superfície. Só o primeiro quadro depois da volta ainda sai na resolução do console.
- Cor de 8 bits (`Gs::setFullColor`; no jogo, sempre na janela ou com escala maior que 1; `--fine 0` desliga). O jogo desenha em 16 bits com pontilhado. Aqui a superfície guarda 8 bits por cor, sem o padrão, e o shader tira o que o pontilhado mais o corte tiram em média: 4 tons com a matriz normal. A matriz das partículas só tem valores positivos, para que muitas camadas transparentes não escureçam o fundo: com ela o fundo sem mudança fica como está, e somas de até 4 tons somem, como no console. Descontar 4 sempre deixa preto em volta da magia; não descontar deixa tudo claro demais. As ondas de calor não descontam nada e arredondam (`kEven`, pedido pelo bit 3 de `DIMX`, que o GS ignora): são até cem cópias da tela umas sobre as outras. Na volta à memória local a cor é arredondada para 5 bits.
- Imagem inteira na janela (`Gs::keep`). O jogo reduz 1280x448 à metade no fim do quadro; em escala 4 sobravam 896 linhas para uma janela de 1080. O port guarda a imagem antes disso, com o tom da tela e o rastro do quadro anterior que a cópia do jogo aplica, e mostra essa. O buffer da tela continua sendo desenhado, para quem o lê.
- As duas juntas, em três cenas, contra a escala 8: o erro cai de 1,76 para 0,87, de 2,41 para 1,34 e de 1,83 para 0,97 em escala 4, sem custo medido. O brilho médio das 19 cenas muda no máximo 0,31 tom em 255.
- Suavização entre quadros (TAA): escrita, medida e retirada. Com a referência em escala 8 alinhada por fração de pixel, o erro sobe em todas as cenas medidas, com a câmera parada ou andando (por exemplo, de 4,16 para 4,89 e de 5,91 para 6,78 em escala 2; de 1,69 para 2,64 em escala 4). O jogo já desenha com o dobro de largura e altura e reduz no fim, então cada ponto é a média de quatro; misturar quadros só borra. Medir sem alinhar engana: em cada escala as amostras caem num lugar diferente da célula.
- Suavização de bordas (FXAA): escrita, medida e retirada, em 2026-12-29. Uma passada sobre a imagem da janela, em 1920x1080, contra a escala 8 alinhada: o erro sobe nas 13 medidas (cinco cenas), em escala 4 de 0,57 para 1,79 e de 0,47 para 1,41, em escala 2 de 1,49 para 2,21, e até em escala 1 (6,39 para 6,44). Ela borra as texturas e os retratos da HUD junto com as bordas, que a redução já suaviza.
- Filtro anisotrópico: escrito no shader (até 4, 8 ou 16 leituras ao longo do eixo maior que o pixel cobre na textura), medido e retirado, na mesma data. As três opções dão o mesmo erro até a segunda casa, porque a câmera do jogo olha de cima e o eixo quase não passa de 4 texels. Em escala 4, a que o jogo escolhe em 1080p, o erro não muda em nenhuma das cinco cenas; em escala 2 cai de 0 a 7% (1,49 para 1,39 na melhor), o que não se vê. O custo também é pequeno (cerca de 1% das imagens por segundo). As texturas são de uma página compartilhada, e cada leitura a mais teria que parar na borda do pedaço carregado.

## Imagens no lugar das texturas

Para os pacotes de texturas ([`port/textures`](../textures/README.md)). Só com um pacote ou com `--extract`; senão `pictures_->generation()` é 0, ou nem há `pictures_`, e o caminho é o de sempre.

- `Gs::remember` guarda os retângulos que o jogo envia para cada endereço, e `Gs::pictured` dá nome à textura pelo conteúdo deles. Não pelo que o desenho usa, que muda, nem pelo resto da memória em volta, que é sobra de outra textura.
- O cenário envia texturas de 8 bits em blocos de 32: um bloco de 8 x 8 são 16 x 16 pontos.
- O alfa do arquivo é sempre o comum. Ele é o contrário no console quando a mistura soma a cor inteira com alfa 0 (C = As e D = Cs) ou quando o teste de alfa é "menor que": `lessIsMore`.
- Nas imagens da HUD (`SCANMSK`), o `CLAMP` que o port já punha diz o tamanho real. Nos textos o `CLAMP` não limita, então `port/app/text.c` põe a altura nos campos que o console não olha, só com pacotes: a fonte tem 130 linhas e é enviada com 132, e a segunda metade começaria no lugar errado.
- A imagem é filtrada pela placa (anisotrópico, com níveis menores), e não pelo filtro do GS. Uma cópia fiel da textura do jogo, ampliada, sai em média 2 tons em 255 diferente, quase tudo nas bordas.
- Texturas de 16, 24 e 32 bits, e as que o jogo desenha, não passam por aqui.

## Velocidade

Medido em 2026-12-27 numa RTX 3060 Ti, escala 4 e 16:9, em 19 estados: de 63 a mais de 150 quadros por segundo no jogo (a cena mais pesada tinha 45).

- `Overlap` (`d3d11_backend.cpp`): o D3D11 faz a placa terminar cada desenho antes do próximo na mesma superfície, e são uns 1.400 por quadro. Os rasterizer ordered views já guardam a ordem de cada pixel, então nas placas NVIDIA o driver é avisado (NVAPI) de que não precisa. Nas outras marcas nada muda, e a cena mais pesada continua mais lenta em escala 4. `CardTest` roda a suíte sintética na placa. Nenhum teste pega a falta de `overlap_.set(false)`: nesta placa o driver sincroniza sozinho quando a superfície passa a ser lida.
- `Gs::strip`: as tiras de triângulos da VU1 (UV, RGBAQ, XYZF2) entram inteiras no lote, sem passar vértice por vértice. O relatório conta em `faixas_em_bloco`.
- Texturas do cenário (`port/app/world_pieces.hpp`): em imagem larga os 5 MB do jogo não bastavam; as que não cabiam eram decodificadas de novo a cada quadro e não apareciam. Agora há mais 24 MB fora da memória do jogo.
- Sem ganho, e por isso fora do código: testar a profundidade antes da textura, ler os quatro texels de uma vez, desenhar sem ordem os retângulos que não se sobrepõem.
- `Gs::holds` olhava a textura inteira, pixel por pixel, a cada uso; agora só os blocos que a superfície ainda guarda (`Memory::full`). A cena mais pesada em 21:9 caiu de 30 para 11 ms por quadro.
- **Malhas** (`gs_mesh.hpp`): os programas da VU1 que desenham o cenário (70, e 72 com reflexo) e os personagens (66, e 68 com reflexo) rodam no vertex shader. `Vif1::mesh` lê a memória da VU1 como o programa, `Gs::mesh` junta os pedaços em lotes e `meshMain` faz as mesmas contas do console, cortando em direção a zero, com `double`. `transform` é a mesma conta no processador, usada quando a placa não tem `double`, quando a malha pode ler o que o lote desenha e quando a textura toca uma superfície mais nova que a memória.
  - Nos personagens, a mistura dos ossos (até quatro por vértice) fica na CPU, em `Vif1::bones`: a placa recebe uma matriz por vértice misturado. A luz e a posição vão para a placa.
  - Com reflexo, a mesma tira sai duas vezes: com o reflexo e com a textura comum.
  - `--check-vu 1` confere cada malha com o pacote do programa, e `tests/test_port_meshes.py` faz isso em quatro cenas; `tests/test_gs_mesh.py` compara a placa com o processador.
  - Em escala maior que 1 aparecem triângulos muito finos que `strip` descarta por não tocarem um pixel do console; em escala 1 a imagem é a mesma.
  - Limite: um resultado além do maior `float` do PC para nele (o console tem uma faixa a mais). Só aconteceria com um vértice no plano da câmera.
  - O shader leva cerca de 1 s para compilar, na abertura do jogo.
- `vifUnpack` (`port/app/vif_unpack.hpp`): as posições com deslocamento somado e o fim de cada cópia iam elemento por elemento; agora vão pelo caminho rápido. De 0,3 a 1,5 ms por quadro.
- Medido em 21:9 com escala 4 (RTX 3060 Ti): com as malhas, a thread do jogo caiu de 50–74% para cerca de 25% de um núcleo, mas o tempo por quadro ficou o mesmo (11 a 12 ms), porque quem limita é a thread do GS. A placa passou a trabalhar de 7 a 12 pontos a mais.
- Envio de texturas: o jogo manda de 600 a 1.300 por quadro. As de 4 bits vão por blocos inteiros (`writeBlocks4`), a comparação com as superfícies olha só as páginas em comum (`shareBlock`, `allInside`) e a marca do que foi escrito é feita por bloco (`fillBlocks`). De 0,5 a 1,0 ms por quadro a menos nas cenas 2, 5 e 10, e perto de 2 ms na 12. A leitura (`readRow`) acontece quase só ao carregar a cena. O custo que resta está espalhado, sem uma função que se destaque.
- PROVISÓRIO: continuam na CPU a versão dos personagens escolhida por `[1019].w` (1086), as partículas, os rastros e os programas pequenos.

## Iluminação extra

`Gs::lightScene`, desligada por padrão. Trabalha sobre a imagem pronta da cena, com a cor e a profundidade que já estão na placa (`Backend::light`, `kLightShader`), e não sobre as luzes do jogo: as sombras do cenário continuam pintadas nas texturas.

- Numa grade de 640 x 448 células, em qualquer escala: o que passa de 60% do brilho vira fonte, cada célula recebe das fontes em volta conforme a distância e o lado para onde está virada, e os cantos fechados escurecem um pouco (no máximo 30%). Um halo suave sai de duas versões borradas das fontes.
- A distância vem da profundidade de 16 bits com os números da projeção do jogo (18 a 1800, `FUN_00141fc8`); a lente é a do quadro (`D_003F8594`).
- Entra antes da primeira peça da HUD: as que chegam pelos caminhos 1 e 2 com uma profundidade só (0, 10 ou máxima), sem teste de profundidade e sem ocupar a largura toda (`Gs::overScene`). Em 19 estados, 260 quadros cada, nada da cena vem depois disso. Sem HUD, entra em `Gs::keep`.
- O jogo pinta de branco, por um quadro, quem leva certos golpes; a luz acompanha esse clarão.
- Medido em 2026-12-29 (RTX 3060 Ti, 16:9, três cenas): de 0,4 a 1,3 ms por quadro em escala 4 e até 2,8 ms em escala 8. Com a câmera andando, a imagem não muda mais de um quadro para o outro do que sem ela.

## Imagem na janela

`present` faz dois passes: redimensiona para 4:3 com Catmull-Rom, alargado ao reduzir para que todo pixel conte (é o que suaviza as bordas em escala 4), e depois dá nitidez como o RCAS do AMD FidelityFX Super Resolution 1.0 (MIT). `--sharp 0..1` ajusta (padrão 0,3; 0 desliga).

`--window LxA` grava o mesmo resultado sem abrir janela: `N_janela.ppm` no jogo, e no `gs_replay` junto com `--large` (`WindowTest`). A limpeza das tarjas pretas não é coberta pelo teste.

## Imagem mais larga que 4:3

Durante o jogo a imagem acompanha a janela, até 21:9; 32:9 é uma opção, para quem escolhe; `--wide 16:9` fixa a proporção (também sem janela, onde o padrão é 4:3). O GS continua desenhando 1280 x 448, e `present` estica para a proporção certa.

- A câmera do jogo mostra mais dos lados, com os planos de recorte e as partículas junto (`port/app/camera.c`).
- A HUD guarda a proporção: `Gs::narrowHud` estreita em torno do centro o que chega pelo caminho 2 com Z 0, 10 ou máximo, menos o que ocupa a largura toda, e as duas funções de margem do jogo a levam para as bordas novas.
- O jogo conta com os 640 pontos do console em mais lugares, e cada um tem a versão larga: figuras e recortes da HUD (`port/app/hud_wide.c`), minimapa (`minimap.c`), brilhos e ondas de calor (`sprites.c`, `ripples.c`), partículas (VF9 em `dma.cpp`) e os números que sobem dos personagens (`labels.c`). `FUN_00177ac8`, `FUN_0018cfc0` e `FUN_0018c4b8` têm uma macro que, sem ser trocada, é a conta original.
- Os raios elétricos têm a abertura refeita no pacote que sai da VU1 (`port/app/ribbon.hpp`).
- Acima de 21:9 aparecia o fundo no lugar de parte do céu: o programa da VU1 descarta o triângulo inteiro quando um vértice fica atrás da câmera ou a mais de 1000 pixels do centro. `keepGuarded` (`gs_mesh.cpp`) desenha o pedaço que se vê. Até 21:9 nada muda.
- Em 32:9 vê-se onde o cenário de algumas fases acaba: placas pretas embaixo da fase terminam antes da borda, e depois delas aparece a cor de fundo. É dado do jogo; o descarte não tem parte nisso (com ele desligado, a imagem é a mesma).
- Fica assim: o reflexo das pedras brilhantes desliza com a posição na tela (0,07 dela, no programa da VU1), e por isso cai em outro ponto que em 4:3.
- A tela de poderes, boosts, bio e registro também acompanha a proporção (`port/app/powers_screen.c`): o original aponta a câmera uma vez, ao abrir, e o port a refaz quando a proporção muda. O recorte das listas que rolam (`flash_clip.c`) e o dos textos (`text_clip.c`) vão junto com o que está dentro deles.
- A escolha de personagem também (`port/app/character_select.c`). O fundo dela, com os dois pedestais, ocupa a largura toda; os heróis (`select_heroes.c`), os anéis e os nomes (`narrowHud` com `sides`) vão até eles sem mudar de forma.
- Os vídeos (`Video::fit`): as cenas da história são 16:9 com faixas pretas na imagem de 4:3, e aparecem sem elas. O que sobra dos lados, neles, na tela inicial, que tem um vídeo de fundo, e na tela de carga, leva a própria imagem ampliada, escura e desfocada (`sidesPixel`).
- Os outros menus com câmera própria e a tela de carga ficam em 4:3 no centro. Vale a última câmera usada: na derrota a do jogo para, e a cena continua larga. A troca vale a partir do quadro seguinte.

## Não suportado (contado no relatório quando aparece)

Névoa, AA1 fora das linhas com blend, mipmaps, filtro de redução diferente do de ampliação, CLUT CSM2, formatos T8H/T4HL/T4HH, transferência local → host, cópia local → local entre formatos de tamanhos diferentes, mistura dos dois circuitos de saída. Z de 24/32 bits interpolado em `float`. Um pacote GIF já em andamento no início do dump é ignorado.
