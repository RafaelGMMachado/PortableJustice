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
  - **AA1 em linhas: não implementado.** FATO (olhando o recorte ampliado de `000411`, 396 linhas com AA1): o raio amarelo fino tem a mesma largura, o mesmo brilho e as mesmas bordas duras no port (sem AA1) e no PCSX2 por hardware; só a posição difere em ~2 px (outro momento). HIPÓTESE (média): o renderizador por hardware do PCSX2 desenha essas linhas sem cobertura parcial, então a referência não mostra a regra do GS. Sem imagem de referência que mostre a cobertura, não há como confirmar a regra (peso por distância ao eixo da linha, alfa × cobertura); implementar sem confirmação seria inventar. O contador `antialias (AA1) ignorado` continua, porque o GS real aplica AA1. Para decidir: dump de linhas com AA1 gravado no renderizador **por software**.
  - HIPÓTESE (média; documentação pública lembrada, **não** conferida): a regra do ponto final. Os dumps não permitem conferir pixel a pixel (referência ampliada e de outro momento). `LINE STRIP`, textura, Z e scissor em linhas só têm teste sintético.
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
- Resultado: 14 savestates × 32 entradas, saída idêntica; ver `GRAPHICS_RESEARCH.md` 6.4. **Ainda não está ligado ao replay do GS.**

## Não suportado (contado no relatório quando aparece)

Névoa, AA1, `SCANMSK`, mipmaps, filtro de redução diferente do de ampliação, CLUT CSM2, formatos T8H/T4HL/T4HH, transferência local → host, cópia local → local entre formatos de tamanhos diferentes, mistura dos dois circuitos de saída. Z de 24/32 bits interpolado em `float`. Um pacote GIF já em andamento no início do dump é ignorado.
