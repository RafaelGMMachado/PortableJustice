# Caminho gráfico do JLH para o port (GS/GIF/VIF/VU1)

Estado em 2026-12-08. Pesquisa estática sobre o asm versionado do ELF (`decomp/asm/`), depois conferida com seis dumps reais do GS (seção 4.1). O replay está em [`port/graphics`](../../port/graphics/README.md).

**Resposta preliminar (HIPÓTESE, confiança média):** traduzir o GS para a GPU do PC é viável, mas não basta. O jogo monta pacotes VIF1 e usa microcódigo VU1 que gera pacotes GIF, então o port precisa de GS **e** de VIF1/VU1. O protótipo proposto mede só o lado GS.

Números desta seção vêm de [`gfx_census.tsv`](gfx_census.tsv), gerado por:

```
python tools/gfx_census.py            # --asm, --census, --closure, --blockers, --out
```

## 1. Censo do caminho gráfico

### 1.1 Microcódigo na `.vutext`

FATO: a seção `.vutext` (`0x0039FFE0`) é formada por três cadeias DMA com `VIF MPG`, com o início e o número de instruções abaixo. HIPÓTESE: as colunas "Entradas na tabela" e `XGKICK` dependem das constantes de codificação VU em `tools/gfx_census.py` (tiradas da documentação pública, ps2tek, e não conferidas nesta tarefa); confirmar desmontando o bloco B com um desmontador VU independente.

<!-- tsv:blocos -->
| Bloco | Início | Instruções | Bytes de código | Entradas na tabela | `XGKICK` |
|---|---|---|---|---|---|
| A | `0x0039FFE0` | 77 | 616 | 3 | 0 |
| B | `0x003A0260` | 1868 | 14944 | 32 | 18 |
| C | `0x003A3D20` | 495 | 3960 | 0 | 0 |

- Envio: `FUN_00146298` manda o bloco B pelo canal DMA 1 (VIF1, portanto VU1) e o bloco A pelo canal 0 (VIF0, VU0); os canais são obtidos em `FUN_00146208`. `FUN_0031a268` (já em C) reenvia o bloco A e `FUN_0031a200` envia o bloco C, ambas no canal 0.
- O bloco B abre com uma tabela de despacho de 38 posições de 2 instruções, 32 delas com desvio. São **32 pontos de entrada**, não 32 programas independentes. As posições sem desvio têm trabalho só na metade superior ou estão vazias; se alguma também é chamada por `MSCAL`, o número de entradas é maior (HIPÓTESE; confirmar pelos operandos de `MSCAL`).
- `XGKICK` é o envio VU1 → GS (PATH1): 18 instruções, todas no bloco B.

### 1.2 Outras fontes de microcódigo e de pacotes

- FATO: a string `vu1floor.bin` é usada em `0x0014B62C` e `0x0014C188`. HIPÓTESE (alta): há microcódigo VU1 fora do ELF, nos arquivos de dados.
- FATO: a constante `0x4A000000` (`MPG`) aparece em `0x0014C1E8`, `0x00178928` e `0x0018F91C`. HIPÓTESE (média): o jogo monta uploads de microcódigo em tempo de execução.
- FATO: 31 chamadas VU0 em modo micro a partir do EE (`vcallms`/`vcallmsr`), todas em `game`.

### 1.3 Funções de DMA do SDK

Papéis lidos do código; os nomes da biblioteca são HIPÓTESES.

| Função | Comportamento observado | Papel |
|---|---|---|
| `FUN_0034a540` | índice menor que 10 → ponteiro da tabela `D_003AB9C0` (10 bases de canal, `0x10008000`...) | obter canal (0 = VIF0, 1 = VIF1, 2 = GIF) |
| `FUN_0034a828` | grava `TADR` e liga `CHCR` com `0x105` | enviar cadeia |
| `FUN_0034a890` | grava `MADR` e `QWC` e liga `CHCR` com `0x101` | enviar bloco normal |

### 1.4 Locais no código, por origem

Contagem estática por local. As linhas `vif_*` são heurísticas (um `lui` com a mesma metade alta que não seja VIF também conta); as de registradores só veem endereços montados por `lui`, não os que chegam por ponteiro.

<!-- tsv:totais -->
| Categoria | game | sdk | middleware |
|---|---|---|---|
| `vif_mscal` | 45 | 0 | 0 |
| `vif_direct` | 46 | 0 | 3 |
| `vif_mpg` | 3 | 0 | 0 |
| `vu_upload_ref` | 4 | 0 | 0 |
| `vu0_vcallms` | 27 | 0 | 0 |
| `vu0_vcallmsr` | 4 | 0 | 0 |
| `chamada_dma_canal` | 8 | 0 | 0 |
| `chamada_dma_cadeia` | 7 | 0 | 0 |
| `chamada_dma_normal` | 2 | 0 | 0 |
| `dma0_vif0` | 11 | 0 | 0 |
| `dma1_vif1` | 7 | 1 | 0 |
| `dma2_gif` | 5 | 1 | 0 |
| `reg_vif0` | 2 | 0 | 0 |
| `reg_vif1` | 1 | 3 | 0 |
| `reg_gif` | 1 | 2 | 0 |
| `fifo_vif` | 0 | 1 | 0 |
| `reg_gs_priv` | 28 | 13 | 0 |

### 1.5 PATH1, PATH2 e PATH3

HIPÓTESE (contagens heurísticas, ver 1.4):

- **PATH1** (VU1 `XGKICK`): 45 constantes `MSCAL` no jogo e 18 `XGKICK` no bloco B.
- **PATH2** (VIF `DIRECT`): 49 constantes `DIRECT`; as três de `middleware` estão em `FUN_0035d198` e `FUN_0035d6d8` (faixa Bink).
- **PATH3** (DMA canal 2): `FUN_0011a5a8` (liga o canal em `0x0011AC30`, e também opera o canal 1), `FUN_003197c0` (espera o canal 2 em `0x00319878` e envia cadeia; aparenta ser o vídeo), `FUN_00147768` e `FUN_001481d8` (envio normal).

**A proporção do desenho por PATH não sai da análise estática, e também não saiu dos dumps** (ver a ressalva na seção 4.1). Ela exige capturar no nível do VIF1/GIF.

### 1.6 Funções que montam ou enviam pacotes e o fechamento

Linhas `funcao` e `resumo` do TSV. Entram as funções com algum local das categorias acima, exceto `reg_gs_priv` e `vu0_*`.

<!-- tsv:resumo -->
| Origem | Funções | Bytes | Em C | Em asm na raiz `render` | Bytes delas |
|---|---|---|---|---|---|
| game | 51 | 82356 | 1 | 28 | 51428 |
| middleware | 2 | 4904 | 0 | 0 | 0 |
| sdk | 2 | 296 | 0 | 0 | 0 |

- A raiz `render` (`FUN_00162070`, [`../progress/CLOSURE.md`](../progress/CLOSURE.md)) tem 805484 bytes, 6,0% em C na data desta pesquisa.
- Só 1 das 51 funções `game` que montam pacotes está em C. `middleware` e `sdk` o port substitui.
- Das funções de envio em `render`, a que mais bytes bloqueia em [`../progress/blockers.tsv`](../progress/blockers.tsv) é `FUN_001ce5a0`. O valor por função está na linha `funcao` do TSV.
- `blockers.tsv` só lista funções em asm, e a alcançabilidade inclui arestas indiretas (aproximação por excesso).

## 2. Dumps do GS do PCSX2 (`.gs`)

### 2.1 Formato

Descrição obtida da leitura do código atual do PCSX2, sem copiar código (fontes: `pcsx2/GS/GSDump.cpp`, `GSDump.h`, `GSState.cpp`, `GSLzma.cpp`, `pcsx2/GSDumpReplayer.cpp` no repositório PCSX2/pcsx2, ramo master, e o guia "How to Create a GS Dump" da wiki do PCSX2). Conferida com seis dumps reais (`state_version` 9). Tudo little-endian.

| Parte | Conteúdo |
|---|---|
| Início | `u32 0xFFFFFFFF`, `u32 header_size` |
| Cabeçalho | 9 `u32`: `state_version`, `state_size`, `serial_offset`, `serial_size`, `crc`, largura, altura, offset e tamanho do screenshot. Os offsets partem do byte 8 |
| Estado | começa em `8 + header_size`, com `state_size` bytes: registradores do GS, os 2 contextos, VRAM, 4 caminhos GIF, `q` |
| Registradores privilegiados | 8192 bytes |
| Pacotes | id `u8`: 0 Transfer (`u8` path, `u32` tamanho, dados); 1 VSync (`u8`); 2 ReadFIFO (`u32`); 3 Registers (8192 bytes) |

- Path do Transfer: 0 = PATH1 antigo, 1 = PATH2, 2 = PATH3, 3 = PATH1.
- Compressão: nenhuma, `.xz` ou `.zst`.
- **O dump não contém VIF nem VU1**: é capturado já no nível GIF.

Hipóteses da pesquisa, depois dos dumps reais:

| Hipótese | Resultado |
|---|---|
| A VRAM começa em `state_size − 84 − 4 MiB` | CONFIRMADA (offset 425): o quadro de fundo do menu decodifica inteiro dali |
| A VRAM é a memória local crua (swizzled) | CONFIRMADA para texturas; os framebuffers desenhados antes do dump **não** estão nela (ver 4.1) |
| O menu usa um subconjunto pequeno do GS (sprites, PSMCT32/T8/T4) | EM PARTE: também há triângulos, alvo PSMCT16 de 1280 de largura, textura PSMCT16 e `HIGHLIGHT` |
| Layout de GIFtag, registradores e swizzle (escritos de memória) | CONFIRMADOS pelo replay dos seis dumps |
| O atalho de dump é Shift+F8 (fontes antigas) | não conferida |

### 2.2 Como gravar (para o usuário)

1. No PCSX2, em Settings > Hotkeys, procurar "GS Dump" e conferir o atalho de "Save Single Frame GS Dump".
2. Nas opções de gráficos, escolher compressão de dump `xz` ou nenhuma (`zst` não é lido).
3. Usar renderizador por software e resolução nativa, para a captura de referência.
4. No menu principal, parado, salvar um dump de um frame e um screenshot PNG. Opcional: um segundo dump dentro de uma fase.
5. Copiar para `local-data/gs-dumps/`. Os arquivos contêm assets do jogo e **nunca vão para o git**.

Depois:

```
python tools/gsdump.py local-data/gs-dumps/<arquivo>.gs.xz
python tools/gsdump_stats.py local-data/gs-dumps/<arquivo>.gs.xz   # --json
python -m unittest tests.test_gsdump                               # JLH_GS_DUMPS=<pasta> se estiver em outro lugar
```

### 2.3 Limites das ferramentas

- `gsdump.py` só lê. Recusa `.zst`, o formato antigo, o path 0, ids desconhecidos e arquivo truncado.
- `gsdump_stats.py` não decodifica o estado inicial: primitivas desenhadas antes de um registrador ser escrito dentro do dump aparecem como `desconhecido`, `PRMODECONT` é assumido 1, e um pacote GIF iniciado antes do dump seria lido errado (aparece em geral como `incompleto` ou registradores estranhos).
- "Framebuffer como textura" compara só o endereço base (`TBP0` igual ao início de um `FRAME` desenhado no dump). Não vê leitura do meio do buffer, nem buffer não redesenhado no frame, e pode acusar memória reutilizada.
- O layout de GIFtag e registradores segue a documentação pública da comunidade (ps2tek).

### 2.4 Licença

O PCSX2 é GPL-3.0+. O leitor é código nosso, escrito a partir da tabela acima; nenhum código do PCSX2 foi aberto na implementação nem copiado. Não usar manuais ou SDK da Sony nem material vazado.

## 3. Arquitetura do `port/graphics`

| Opção | Prós | Contras |
|---|---|---|
| **(a)** Traduzir o GS para a GPU | Independe do decomp das funções de desenho; testável já com dumps | Framebuffer como textura, alpha de destino e reinterpretação de formatos são difíceis; sozinha não executa o VU1 |
| **(b)** Interpretar ou recompilar o VU1 (e VIF1) | Fiel; o conjunto é finito (bloco B e `vu1floor.bin`, mais o que `MPG` montado em execução revelar) | Flags e temporização do VU exigem cuidado; não é testável só com `.gs` |
| **(c)** Renderizador novo acima do jogo | Melhor qualidade e liberdade (widescreen, resolução) | Exige as funções de desenho em C; custo preso ao fechamento do subsistema (seção 1.6) |

**Recomendação:** (a) + (b), com interpretador VU1 primeiro e substituição nativa por ponto de entrada depois, se valer a pena. (c) fica como evolução por tela. (a) + (b) também precisam que o código que monta os pacotes rode no PC (em C, ou emulando o EE), e hoje quase nada dele está em C.

## 4. Protótipo (só a opção (a))

Alvo inicial: uma tela de menu.

- Ferramentas (feitas): censo, leitor de dump e estatísticas em Python, só com a biblioteca padrão.
- Feito, em [`port/graphics`](../../port/graphics/README.md): C++20, núcleo GS (memória, estado, lista de desenho) separado do backend D3D11 offscreen com WARP.

| Passo | Conteúdo |
|---|---|
| 5 | **Decisão humana:** gravar os dumps, rodar as estatísticas, registrar aqui e confirmar o escopo |
| 6 | Toolchain (`zig c++` ou Build Tools + CMake) e memória do GS: endereçamento, upload e CLUT dos formatos vistos |
| 7 | GIF → registradores → vertex kick → lista de desenho |
| 8 | Backend D3D11; saída em PPM; recurso não suportado é contado e relatado |
| 9 | `tools/gs_compare.py`: saída contra a captura de referência |

**Critério de sucesso do replay:** ≥ 95% dos pixels a até ±8 por canal da referência, nenhuma primitiva descartada sem registro e duas execuções em WARP com saída idêntica.

**Situação:** passos 5–9 feitos. Menu em 69,2% (era 70,3% antes da 3ª rodada): **critério não atingido**; os outros dois itens (nada descartado sem registro, saída repetível) passam. Causas separadas (referência x port), números por dump e como o quadro comparado é escolhido em [`port/graphics/README.md`](../../port/graphics/README.md#terceira-rodada-o-que-é-referência-e-o-que-é-erro-do-port-2026-12-09-warp) e em 4.2. Próximo passo: regravar o menu com a configuração das sessões novas e, se possível, no renderizador por software.

### 4.1 O que os seis dumps mostraram (passo 5)

Contagens de `tools/gsdump_stats.py`; cada dump cobre 4 VSyncs. `006` tela preta, `018` menu, `051`/`059`/`124` fase e pausa, `108` poderes.

| Item | FATO |
|---|---|
| Primitivas | menu: 840 sprites, 48 em strip, 12 triângulos; `108`: 25,7 mil em strip; fase: 150–170 mil em strip, mais sprites e 32 pontos; nenhuma linha ou fan |
| Texturas | PSMT8 e PSMT4 com CLUT PSMCT32 CSM1, PSMCT32, PSMCT16; `MODULATE`, `DECAL`, `HIGHLIGHT`, `HIGHLIGHT2` |
| Uploads | só host → local, em PSMCT32 e PSMT4 |
| Alvos | desenho em PSMCT16 de 1280 de largura (base `0x0000`), com dithering; exibição em dois buffers PSMCT32 de 640 (`0x2300`, `0x2BC0`); na fase, alvos de 128 de largura |
| Framebuffer como textura | em todos: `0x0000` é lido como PSMCT16 para reduzir 1280×448 a 640×224; na fase, também os alvos de 128 |
| Blend | `(Cs-Cd)*As+Cd` e `*FIX` em todos; a fase usa também `(Cd-Cs)*As+Cs`, `(Cd-0)*As+Cs`, `(0-Cs)*As+Cs`, `(Cs-0)*FIX+Cd` |
| Testes | alpha `NEVER` com `FB_ONLY`, `GREATER`, `LESS`, `ALWAYS`; Z `ALWAYS`, `GEQUAL`, `GREATER`; nenhum teste de alpha de destino |
| Ausentes | névoa, antialias, PSMCT24, CLUT CSM2, transferência local → local, ReadFIFO |

Em mais 31 dumps gravados depois (2026-12-08/09, 37 no total) aparecem também: linhas (`LINE`, sem textura, gouraud, com blend, parte com `AA1`) e cópia local → local (PSMCT16, de `0x0000` para uma área de textura, em dois deles). O replay trata as duas; o `AA1` continua ignorado.

- HIPÓTESE (alta): o menu tem um fundo em vídeo (blocos PSMCT32 que somam 640×224, reenviados a cada quadro).
- FATO: nos seis dumps, o buffer exibido no início do dump está sem imagem na memória local (nos 31 posteriores, 20 a têm e é ela que a captura embutida mostra). HIPÓTESE (alta): os dumps foram gravados com o renderizador **por hardware** do PCSX2, e o screenshot embutido tem resolução interna ampliada.
- **Ressalva sobre PATH.** FATO: todos os transfers dos seis dumps, inclusive os uploads de textura, vêm marcados com o mesmo path (PATH1). HIPÓTESE (alta): o PCSX2 junta os caminhos ao gravar, então a proporção por PATH não sai destes dumps. Não conferido no código do PCSX2 (não há cópia local).

### 4.2 Terceira rodada: referência x erro do port

Comando: `python tools/gs_report.py local-data/gs-dumps local-data/sessoes` (37 dumps, duas execuções com `index.html` e `resumo.json` idênticos). Detalhes e hipóteses testadas em [`port/graphics/README.md`](../../port/graphics/README.md#terceira-rodada-o-que-é-referência-e-o-que-é-erro-do-port-2026-12-09-warp).

**Corrigido no port (único erro real achado):** a saída de vídeo esticava 224 → altura da captura com o centro de pixel e sem deslocamento de campo. Agora: bilinear alinhado nas bordas (primeira e última linha do buffer nas da saída) e deslocamento vertical por campo (−0,05 e −0,4 linha). Medida: PCSX2 contra PCSX2 (memória inicial reamostrada, 20 dumps) de 76–93% para 93–96%. Teste sintético: `test_output_stretch_puts_first_and_last_lines_on_the_edges_and_offsets_by_field`.

**Não é erro do port (FATO medido):** estáticos sem reamostrar 99,4–99,6% a ±8; as 17 sessões antigas têm referência deslocada (+1, +1) px; nos movimentados a câmera, as partículas e os projéteis mudam entre a captura e o VSync usado.

**Piores casos, imagens (port antes | port depois | PCSX2):**

| Dump | Antes → depois | O que se vê | Causa |
|---|---|---|---|
| `000420` (tiros) | 22,9 → 22,5 | mesma cena e mesmos personagens; no PCSX2 há um clarão de cano à esquerda que o port ainda não tem e os rastros dos tiros estão em outras posições; o quadro inteiro está mais acima | momento: deslocar o port 7 px (dy = 7) sobe de 22,5% para 47,1%; 66% do quadro é textura de chão que muda com a câmera e as áreas lisas batem só 40,7%. Não é erro do port. |
| `000737` (fogo do Darkseid) | 48,4 → 54,1 | o fogo e a barra de vida são iguais a olho nu; as faíscas (partículas) estão em outros lugares | partículas aleatórias nunca batem a ±8; o ganho (+5,7) é o deslocamento por campo (VSync 1) |
| `234120` | 35,7 → 34,6 | mesma rua, grade e personagem em outras posições (a câmera andou) | momento; com deslocamento global (−2, +2) sobe a 38,3% |
| `235849` | 40,5 → 41,5 | o raio cor-de-rosa e o herói estão em posições diferentes | momento (cena dinâmica; deslocamento global não ajuda: 41,5%) |
| `234031` | 41,4 → 40,7 | mesma cena; o herói e o círculo azul estão em outra posição/pose | momento; (+2, +1) dá 47,4% |
| `233950` (raio do Superman) | 68,9 → 67,2 | cena quase igual (raio vermelho na mesma coluna); a textura da van está 1–2 px deslocada | referência antiga (+1, +1): sobe a 76,1%; o resto é textura fina |

**AA1 em linhas (8 dumps):** não implementado, ver README; no recorte de `000411` a linha do port e a do PCSX2 são iguais em largura e brilho.

**Tabela dos 37 (porcentagem ±8 do quadro usado; regiões da referência: parcela do quadro: ±8 dentro dela; deslocamento global = só diagnóstico):**

| Dump | Antes | Depois | Δ | liso (parcela: ±8) | textura | borda | desloc. global (dx,dy): % |
|---|---|---|---|---|---|---|---|
| 230006 | 100.0 | 100.0 | +0.0 | 100%: 100.0 | 0%: - | 0%: - | (+0,+0): 100.0 |
| 230018 | 70.3 | 69.2 | -1.1 | 68%: 83.8 | 26%: 43.0 | 6%: 12.5 | (+1,+1): 74.5 |
| 230051 | 65.8 | 64.5 | -1.3 | 37%: 81.0 | 58%: 57.1 | 5%: 26.4 | (+1,+1): 73.9 |
| 230059 | 73.9 | 68.4 | -5.5 | 52%: 87.5 | 40%: 53.4 | 8%: 19.6 | (+1,+1): 74.8 |
| 230108 | 82.6 | 82.2 | -0.4 | 79%: 93.9 | 13%: 49.3 | 8%: 18.0 | (+1,+1): 85.8 |
| 230124 | 78.0 | 71.7 | -6.3 | 47%: 85.5 | 48%: 62.5 | 5%: 27.6 | (+1,+1): 80.4 |
| 232341 | 61.5 | 60.6 | -0.8 | 44%: 76.0 | 50%: 51.5 | 6%: 21.3 | (+1,+2): 74.0 |
| 232401 | 66.8 | 65.1 | -1.8 | 41%: 83.0 | 50%: 57.8 | 8%: 19.1 | (+1,+1): 73.4 |
| 232432 | 51.6 | 51.7 | +0.2 | 39%: 68.6 | 56%: 43.8 | 6%: 13.7 | (-1,+2): 62.3 |
| 233950 | 68.9 | 67.2 | -1.7 | 42%: 83.3 | 52%: 59.3 | 6%: 20.5 | (+1,+1): 76.1 |
| 234002 | 66.7 | 61.7 | -4.9 | 45%: 77.3 | 50%: 52.4 | 5%: 19.8 | (+1,+2): 77.0 |
| 234011 | 49.7 | 49.9 | +0.2 | 42%: 62.4 | 53%: 43.2 | 5%: 14.4 | (+2,+1): 54.8 |
| 234031 | 41.4 | 40.7 | -0.7 | 41%: 54.6 | 51%: 33.4 | 8%: 15.4 | (+2,+1): 47.4 |
| 234057 | 61.9 | 60.3 | -1.5 | 31%: 77.4 | 63%: 54.8 | 5%: 25.5 | (+1,+1): 70.9 |
| 234120 | 35.7 | 34.6 | -1.1 | 25%: 46.8 | 66%: 33.0 | 9%: 12.6 | (-2,+2): 38.3 |
| 234140 | 75.1 | 73.0 | -2.1 | 48%: 86.8 | 47%: 64.5 | 5%: 18.4 | (+0,+1): 79.8 |
| 234219 | 55.9 | 54.5 | -1.4 | 44%: 65.3 | 50%: 48.9 | 6%: 21.9 | (+1,+1): 61.4 |
| 235615 | 81.6 | 82.0 | +0.4 | 65%: 92.4 | 32%: 64.1 | 3%: 51.2 | (+0,+0): 82.0 |
| 235634 | 92.0 | 92.4 | +0.4 | 79%: 99.1 | 13%: 81.4 | 8%: 45.5 | (+0,+0): 92.4 |
| 235731 | 92.4 | 92.7 | +0.3 | 80%: 99.1 | 12%: 79.1 | 8%: 45.8 | (+0,+0): 92.7 |
| 235831 | 73.9 | 81.2 | +7.3 | 45%: 91.6 | 48%: 77.7 | 7%: 39.4 | (+0,+0): 81.2 |
| 235843 | 82.4 | 93.2 | +10.8 | 48%: 98.4 | 47%: 91.6 | 5%: 56.7 | (+0,+0): 93.2 |
| 235849 | 40.5 | 41.5 | +1.0 | 50%: 49.6 | 44%: 35.0 | 5%: 21.0 | (+0,+0): 41.5 |
| 000411 | 78.5 | 79.7 | +1.2 | 36%: 92.6 | 60%: 75.4 | 5%: 35.9 | (+0,+0): 79.7 |
| 000420 | 22.9 | 22.5 | -0.4 | 31%: 40.7 | 66%: 14.3 | 4%: 15.4 | (+0,+2): 23.8 |
| 000432 | 63.2 | 70.1 | +6.9 | 43%: 93.8 | 54%: 53.5 | 3%: 23.3 | (-1,+0): 78.8 |
| 000440 | 67.5 | 76.1 | +8.6 | 43%: 95.3 | 54%: 63.5 | 3%: 24.3 | (+0,+0): 76.1 |
| 000506 | 50.5 | 62.9 | +12.5 | 22%: 82.8 | 72%: 61.0 | 6%: 17.1 | (+0,+0): 62.9 |
| 000517 | 72.2 | 74.3 | +2.1 | 28%: 88.5 | 68%: 71.4 | 4%: 26.8 | (+0,+0): 74.3 |
| 000716 | 54.6 | 54.8 | +0.2 | 63%: 66.8 | 35%: 35.8 | 3%: 22.8 | (+2,+2): 65.2 |
| 000737 | 48.4 | 54.1 | +5.7 | 46%: 69.2 | 44%: 45.6 | 10%: 20.9 | (+0,+0): 54.1 |
| 000856 | 75.1 | 77.0 | +1.9 | 37%: 85.5 | 59%: 74.5 | 4%: 36.9 | (+0,+0): 77.0 |
| 000946 | 69.3 | 82.5 | +13.1 | 30%: 90.6 | 66%: 81.5 | 5%: 42.6 | (+0,+0): 82.5 |
| 000958 | 62.4 | 75.8 | +13.5 | 28%: 84.3 | 67%: 75.4 | 6%: 39.4 | (+0,+0): 75.8 |
| 001150 | 83.0 | 85.3 | +2.2 | 40%: 94.7 | 56%: 82.1 | 4%: 39.7 | (+0,+0): 85.3 |
| 001315 | 78.8 | 77.8 | -1.0 | 43%: 88.7 | 53%: 72.0 | 4%: 41.0 | (+0,+0): 77.8 |
| 001320 | 84.3 | 82.0 | -2.3 | 42%: 92.6 | 54%: 77.3 | 4%: 37.6 | (+0,+0): 82.0 |

Média dos 37: 67,00 → 68,47. Melhoram 19, pioram 17 (14 nas 17 sessões antigas, pelo motivo do item 3, mais `000420` −0,4, `001315` −1,0 e `001320` −2,3, cenas que se mexem). Nenhuma variação passa de 6,3 pontos para baixo. Se a pessoa preferir não piorar as antigas, basta zerar `kFieldOffset` (uma linha em `gs_replay.cpp`): perde-se o ganho dos 20 novos.

Quinta rodada (menu: vídeo de fundo x áreas do jogo, critério proposto): `docs/port/GRAPHICS_MENU_CRITERIO.md`.

## 5. Riscos

- **Maior risco, parcialmente coberto (4ª rodada, ver 6.2):** VIF1/VU1. Um bom replay não prova que o port desenha. O interpretador Python do bloco B reproduz 100% das palavras que escreve em 1 dos 10 savestates (404/404), 59/68 em outro e 26/212 em um terceiro; nos outros 7 nenhuma entrada gera pacote verificável. Falta uma gravação alinhada (savestate + `.gs` no mesmo quadro) e portar para C++.
- **Savestates `.p2s` valem só para o PCSX2 2.9.131.0** (versão fixada pela pessoa); o leitor `tools/p2s_reader.py` falha com mensagem clara se uma entrada faltar ou tiver tamanho diferente, mas o layout de `PCSX2 Internal Structures.dat` (registradores do VU1) é HIPÓTESE conferida só nestes 10 arquivos.
- Tabelas de swizzle podem estar mal documentadas em fontes públicas; um erro aparece como textura embaralhada.
- O formato `.gs` muda entre versões do PCSX2; o leitor só registra `state_version` (ainda não há lista de versões aceitas para validar); um layout diferente aparece como erro de tamanho/truncamento ou pacote desconhecido.
- A referência do PCSX2 pode ter deinterlace, escala ou recorte; ajustar a captura antes de relaxar o limiar.
- O menu usa o player SWF e pode ter vídeo Bink ao fundo: bom primeiro alvo, mas não representa o desenho 3D.

## 6. PS2Recomp como referência

[PS2Recomp](https://github.com/ran-j/PS2Recomp) (GPL-3.0) recompila o ELF inteiro para C++ e tem um runtime próprio: GS só em software, VU1 interpretado e módulos IRX originais executados no IOP. O código dele não pode ser copiado para este repositório, porque o JLH será publicado e a licença o contaminaria. Serve de três formas:

- **Oráculo do VU1 (substituído pelo PCSX2, ver 6.2):** rodar o JLH no runtime dele, capturar a entrada do VIF1 (DMA canal 1) e comparar a saída do nosso interpretador do bloco B (`0x003A0260`, 1868 instruções, 32 entradas) com a dele. Fecha o risco da seção 5 sem depender do decomp das funções de desenho.
- **Captura do VIF1:** a mesma execução gera os pacotes que montam a lista de desenho, um complemento dos dumps `.gs`, que só mostram o lado GS.
- **Rede de segurança:** recompilação total do que não for decompilado (Bink, Seidel, restos), caso o fechamento de algum subsistema não chegue a 100%.

Só se comparam resultados (pacotes, registradores, imagens); a implementação daqui é escrita a partir da documentação pública.

### 6.1 Teste de viabilidade (09/12/2026)

Teste feito em 09/12/2026 (PS2Recomp commit `ccc1655`, MSVC 2022; tudo em pasta fora do repositório).

**FATO OBSERVADO**
- `tools/make_ps2recomp_config.py` gera CSV (10024 funções do censo) e TOML (formato conferido contra o `config_manager.cpp`: `ghidra_output`, `[[jump_tables.table]]`); `--asm-dir` acrescenta as 113 tabelas `jtbl_` do asm.
- O recompilador (`ps2_recomp`) processa o ELF em ~25 s: 10027 arquivos, 237 MB de C++, 0 erros e 3834 avisos de controle de fluxo (JR/JALR não resolvidos; `tools/ps2recomp_jr_report.py`: 10696 pontos `jalr`, 191 `jr` em funções que já usam tabela, 3 `jr` sem tabela, todos em `cxx_runtime`/libgcc).
- O runtime dele não compila no MSVC como veio: `__attribute__((flatten/always_inline))` em `gs/ps2_gs_memory.cpp` e `gs/gs_cpu_backend.cpp` (corrigido só no clone). Com `/GL`+LTCG o link de ~10 mil funções não termina (sem progresso por mais de uma hora); sem LTO (`-DPS2X_ENABLE_LTO=OFF`, RelWithDebInfo, Ninja) compila e linka (145 MB, ~1 h de compilação em prioridade baixa).
- O executável sobe (janela raylib, áudio), carrega o ELF, roda a inicialização do jogo e chama `GsSetCrt`/`GsPutIMR`. Depois fica preso em `0x351440`: laço que espera a resposta do IOP a um bind de RPC (`FUN_00350b78`; registrador SIF `0x80000002`). Nenhum módulo IRX é carregado e nenhum pacote chega ao GIF/VIF (`gif=0`, `vif=0`). Repetido com o ELF dentro do disco extraído (`cdRoot` = pasta do ELF): mesmo ponto.

**HIPÓTESE**
- O IOP dele não atende o primeiro bind de RPC do jogo (provavelmente um serviço que o `ps2xIOP` não emula). Não investiguei o `ps2xIOP`.

**Resposta:** o JLH NÃO chega ao menu no PS2Recomp sem trabalho adicional no lado IOP. Sem menu não há captura do VIF1 por esse caminho.

**Recomendação:** não gastar mais tempo agora. Retomar só se o VIF1/VU1 ficar travado por outro caminho; o próximo passo seria ver qual RPC o jogo espera (`FUN_00351070` com `0x80000002`) e se o `ps2xIOP` tem um serviço para ele.

### 6.2 Oráculo PCSX2: interpretador do VU1 contra savestates (4ª rodada, 09/12/2026)

Versão do PCSX2 FIXADA: **2.9.131.0** (savestates ficam inválidos após atualização; nada abaixo vale para outra versão). Ferramentas: `tools/p2s_reader.py` (leitor), `tools/vu_isa.py` (decodificador), `tools/vu1_interp.py` (interpretador), `tools/gif_stream.py`, `tools/vu1_blockb.py` (lê o bloco B do ELF, só em memória), `tools/vu1_check.py` (conferência; tabela completa em `docs/port/vu1_savestates.tsv`, 320 linhas = 10 savestates x 32 entradas). Regras do VU usadas: documentação pública (VU User's Manual, ps2tek); nenhum código de outro projeto foi copiado.

**FATO OBSERVADO (formato)**
- O `.p2s` é um zip, mas as entradas usam **Zstandard (método 93)**, que o `zipfile` da biblioteca padrão não lê. O leitor lê o índice com `zipfile`, extrai os bytes brutos e descomprime com o módulo `zstandard` (instalado só na máquina de quem lê; sem ele, mensagem clara). Os testes sintéticos usam métodos 0/8 e só a biblioteca padrão. Entradas: `eeMemory.bin` (32 MB), `eeHwRegs.bin`, `vu1MicroMem.bin`, `vu1Memory.bin` (16 KB cada), `PCSX2 Internal Structures.dat` etc.
- Em todos os 10 savestates a micromemória do VU1 tem o bloco B inteiro: 1868/1868 instruções iguais às do ELF (posição VU 0). Em `eeHwRegs`: VIF1_STAT é 0x80 (DBF=1, TOP=0x100) nos 01, 03, 08 e 10, e 0 (TOP=0x27B) nos demais; VPS=0 (ocioso), FBRST=0, NUM=0, CYCLE=0x101, BASE=0x100, OFST=0x17B (os dois buffers de entrada, 0x100 e 0x27B), ITOPS=ITOP varia por quadro (0x20, 0x1F, 0x240, 0x80, 0x8, 0x8, 0x6, 0x240, 0x20, 0x80 nos savestates 01..10). DMA canal 1: CHCR=0x45, QWC=0, TADR=0x004D2300 igual nos 10 (cadeia concluída, STR=0). Logo nenhum XGKICK pendente é visível nos registradores: todos foram tirados com VIF1/DMA1 ociosos, depois da última execução do VU1.
- Os pacotes GIF gerados pelo VU1 continuam na memória de dados (35 tags PACKED com EOP, p.ex. NLOOP 50, 4 registradores UV/NOP/RGBAQ/XYZF2 no savestate 02, endereço 384).

**HIPÓTESES**
- ITOP é um parâmetro de contagem de vértices (valores pequenos e variáveis; confiança média; confirmar vendo `XITOP` usado como contador no microcódigo: 13 `XITOP` e 19 `XTOP` no bloco B).
- Layout dos registradores do VU1 em `Internal Structures.dat` (`vuMicroRegs` + 0x652; VF0 confere nos 10): confiança média.

**Conferência (vu1_check)**: cada uma das 32 entradas é executada sobre o estado salvo (dados, VF/VI/ACC/flags, TOP, ITOP) e o pacote do XGKICK é comparado, palavra a palavra, com a memória salva pelo PCSX2. Só se contam palavras que o microcódigo escreveu na execução, e cada entrada roda de novo com essas palavras "envenenadas" (0xA5A5A5A5) para não contar valor herdado. Regra de escolha da melhor entrada (explícita, não por número): >= 8 palavras escritas, maior fração igual, depois mais palavras.

| Savestate | Resultado da melhor entrada |
|---|---|
| 02 | entrada pc=66: **404/404** palavras escritas iguais (pacote de 804 palavras), também com envenenamento |
| 07 | pc=66: 59/68; as 9 diferentes são 1 ulp em x, y de conversões com "número mágico" (ADD com 0x49008000) e z: o dado de entrada nesses 3 vértices parece diferir (HIPÓTESE; não é arredondamento, ver variantes) |
| 09 | pc=66: 26/212 |
| 01, 03, 04, 05, 06, 08, 10 | nenhuma entrada gera pacote fechado com palavras escritas suficientes: o estado salvo não corresponde a nenhuma execução reproduzível do bloco B com a memória de dados atual (HIPÓTESE: salvos entre quadros, com o buffer de entrada já substituído) |

Antes/depois (variantes medidas, iguais/escritas nas melhores entradas 02, 07, 09; `vu1_check.py --variantes`): **adotada (truncar + interlock) 404/404, 59/68, 26/212**; arredondar ao mais próximo 261/404, 53/68, 26/212; MADD fundido 404/404, 59/68, 26/212 (indiferente); sem interlock de VF/ACC 54/404, 12/68, 26/212. Conclusão medida: o PCSX2 destes savestates trunca (modo "chop") e a leitura de VF com escrita pendente espera o resultado. Ainda não medi: flags MAC/status (poucas leituras; hazards listados na tabela), latência de DIV (leituras de Q pendente ocorrem só em execuções que não fecharam pacote).

**Instruções do VU1 que faltam**: o bloco B só usa 51 mnemônicos superiores e 33 inferiores, todos implementados. Não implementadas (levantam `Unsupported`, nenhuma está no bloco B): E-unit (ESADD, EATAN..., MFP, WAITP), R (RNEXT, RGET, RINIT, RXOR), bits D/T, desvio dentro de slot de atraso. Cinco palavras inferiores do bloco B (pcs 181, 1588, 1592, 1766, 1770, `0x…3D` com os campos 10:6 = 0xC) não estão no manual: tratadas como NOP (HIPÓTESE); XGKICK lê o pacote no instante da emissão.

**Correspondência por estado com os dumps `.gs`: NÃO foi possível com os 37 dumps antigos (a seção 6.3 mostra que com pares gravados na ordem certa é possível).** Procurei, nos dados PATH1 dos 37 dumps (`gs-dumps/` e `sessoes/`), uma janela de 8 qwords do meio de cada um dos 35 pacotes GIF achados nas memórias do VU1: **0 achados**. Os savestates não foram gravados no mesmo quadro de nenhum dump (e `GS.bin` é o estado do GS, não um fluxo GIF). Dump mais recente existente: `sessoes/20261209_000823/gs/…20261209001320.gs.xz`; não há dump posterior e o formato não diz se foi gravado em Software, então não afirmo isso. **O que gravar:** com o PCSX2 2.9.131.0 em Software, pausar no menu (cena estática), gravar o dump `.gs` e **logo em seguida, sem avançar o quadro**, o savestate (ou o contrário, com a emulação pausada entre os dois). Melhor ainda: um savestate imediatamente antes de um quadro e o dump `.gs` desse quadro, para que o GIF do PATH1 do dump seja comparável byte a byte com a saída do interpretador.

**Próximo passo:** portar `vu1_interp.py` para C++ em `port/graphics`, com os mesmos testes (savestate 02 como caso dourado) e a tabela de variantes como regressão.

### 6.3 Pares dump + savestate em menus estáticos (09/12/2026, PCSX2 2.9.131.0)

Gravação da pessoa: pausar, dump `.gs` e savestate logo depois (pares 11 a 14, em `local-data/gs-dumps` e `local-data/savestates-novos`, fora do git). Conferência com `tools/vu1_vs_dump.py` (procura no dump os pacotes GIF com a mesma tag e o mesmo tamanho e compara só as palavras que o microcódigo escreveu).

**FATO OBSERVADO**
- O interpretador reproduz a memória do VU1 salva pelo PCSX2 nos savestates 12, 13 e 14: 364/364, 212/212 e 92/92 palavras escritas (a melhor entrada, pc=66). O 11 deu 10/16 (VU1 ocioso, ITOP=0).
- **Par 14: o pacote gerado pelo interpretador (45 qwords, NLOOP 11, NREG 4) é idêntico, nas 92 palavras escritas, a um pacote PATH1 do dump** (as mesmas palavras que o PCSX2 mandou ao GS).
- Pares 12 e 13: o dump contém pacotes com a mesma tag e o mesmo tamanho; ST e RGBAQ iguais, XYZ2 diferente em poucas unidades (par 12: 263/364 palavras iguais; X/Y diferem de 1 a 2 unidades de 1/16 pixel e Z de algumas dezenas). 
- Interpretador, savestate e dump concordam na estrutura (prim, regs, nloop).

**HIPÓTESE**
- Nos pares 12 e 13, o dump e o savestate são de quadros vizinhos com uma animação leve (a cena não está 100% parada); por isso só XYZ2 muda. Não confirmado (não medi o quadro seguinte).

**Efeito:** o risco "o port desenha o que o VU1 manda?" cai: a aritmética do bloco B (truncamento, interlock, XGKICK) está confirmada contra o PCSX2 em 4 savestates (02, 12, 13, 14) e contra o fluxo do GS em 1 pacote (par 14). Falta portar para C++ e ligar ao replay do GS.

### 6.4 Interpretador do VU1 em C++ (5ª rodada, 09/12/2026, PCSX2 2.9.131.0)

Código: `port/graphics/vu1_interp.{hpp,cpp}` (porta de `tools/vu1_interp.py`; sem dependência do replay) e `port/graphics/vu1_tool.cpp` (alvo `vu1_tool` em `tools/build_port.py`, i386 com zig, `-O2 -Wall -Wextra` sem avisos). Ponte: `tools/vu1_state.py` (extrai o estado do `.p2s` com `p2s_reader` para um binário em pasta temporária; roda a ferramenta; roda o Python no mesmo formato) e `tools/vu1_cpp_check.py` (conferência e tempos). Testes: `tests/test_vu1_cpp.py`. Tabela de contagens e hashes (sem bytes do jogo): `docs/port/vu1_cpp.tsv`. Nenhum código de outro projeto foi copiado; as regras são as já documentadas no Python.

**Desenho.** O float do VU (sem Inf/NaN, denormal = 0, truncamento, estouro = ±0x7FFFFFFF) é exato em inteiros, como no Python; onde o Python usa inteiros sem limite, o C++ usa 64 bits no caminho comum e um inteiro de 512 bits quando a diferença de expoentes é grande (o resto vira "sticky" e o resultado de truncamento/arredondamento é o mesmo). A decodificação é feita uma vez (`Program`) e compartilhada entre execuções; cada `Machine` copia os 16 KB de dados e roda uma entrada. Instrução fora do conjunto (E-unit, R, MFP...) termina a execução com `error = "Unsupported: ..."`, a mesma mensagem do Python.

**FATO OBSERVADO (equivalência C++ × Python).** Nos **14 savestates** de `local-data` (01–10 e 11–14), nas **32 entradas** do bloco B de cada um (448 execuções), a saída do C++ é idêntica à do Python em tudo que se comparou: terminou/erro, ciclos, passos, os 5 contadores de hazard, a sequência de pcs, cada pacote XGKICK (pc, ciclo, endereço, fechou, bytes e máscara das palavras escritas), VF/VI/ACC, MAC/status/clip/Q/I e a **memória de dados final inteira**. Resumo por savestate (fonte: `docs/port/vu1_cpp.tsv`; "palavras escritas" soma os pacotes fechados das 32 entradas):

| Savestate | Entradas idênticas | XGKICK (fechados) | Palavras escritas iguais C++ = Python |
|---|---|---|---|
| 01 | 32/32 | 7 (1) | 0/0 |
| 02 | 32/32 | 10 (6) | 2042/2042 |
| 03 | 32/32 | 9 (2) | 0/0 |
| 04 | 32/32 | 10 (2) | 0/0 |
| 05 | 32/32 | 11 (2) | 0/0 |
| 06 | 32/32 | 10 (2) | 0/0 |
| 07 | 32/32 | 11 (4) | 160/160 |
| 08 | 32/32 | 7 (1) | 0/0 |
| 09 | 32/32 | 11 (5) | 744/744 |
| 10 | 32/32 | 6 (1) | 0/0 |
| 11 | 32/32 | 10 (6) | 984/984 |
| 12 | 32/32 | 11 (4) | 858/858 |
| 13 | 32/32 | 11 (5) | 818/818 |
| 14 | 32/32 | 10 (6) | 470/470 |

(0/0: o estado salvo não corresponde a nenhuma execução reproduzível, ver 6.2; o C++ e o Python concordam também nesses.) Além dos savestates, o teste compara C++ e Python em 1 440 programas aleatórios de semente fixa (3 sementes × 480 trechos de 2 pares, com instruções superior e inferior sorteadas, registradores, memória, tags GIF e flags aleatórios; a semente 11 repete com `--round-nearest`, `--fused-madd` e `--no-interlock`) e na aritmética de float em 3 824 pares (valores especiais, expoentes próximos e distantes, nos dois modos de arredondamento): tudo idêntico.

**Contra o PCSX2 (memória salva do VU1, entrada pc=66, sem envenenamento):** 404/404 (02), 364/364 (12), 212/212 (13), 92/92 (14); o 11 dá 10/16 (VU1 ocioso, ITOP=0). São os mesmos números do Python (6.2 e 6.3): o C++ não mudou o que foi medido.

**Par 14 (ponta a ponta).** O pacote gerado pelo C++ (45 qwords, NLOOP 11, NREG 4, 92 palavras escritas) é **idêntico, nas palavras escritas, a um pacote PATH1 do dump** `…20201025` (`tools/vu1_cpp_check.py --par 14=<dump>`; teste `test_pair_14_packet_appears_in_the_dump`). Dos 4 pacotes (fechados, ≥ 4 qwords, com palavras escritas) que as 32 entradas geram nesse savestate, 1 aparece no dump (os outros 3 são execuções de entradas que não correspondem ao quadro, mesmo critério do 6.3). Nos pares 11, 12 e 13 nenhum pacote é idêntico (12 e 13: só XYZ2 difere, quadros vizinhos com animação de respiração, confirmado pela pessoa em 6.3; 11: VU1 ocioso).

**Desempenho (FATO medido nesta máquina, `-O2`, i386, 1 thread; média de 50 repetições por entrada).** Passos: ~50–100 ns por par superior/inferior (30 000 passos: 1,5–2,0 ms). Por execução de entrada:

| Savestate | Todas as 32 entradas: C++ / Python | Entradas que fecham pacote: C++ / Python | Razão |
|---|---|---|---|
| 11 | 737 µs / 94,7 ms | 117 µs / 19,6 ms (4) | 168× |
| 12 | 154 µs / 24,0 ms | 162 µs / 33,8 ms (3) | 208× |
| 13 | 314 µs / 39,8 ms | 75 µs / 12,1 ms (3) | 162× |
| 14 | 237 µs / 31,7 ms | 36 µs / 6,0 ms (3) | 165× |

(As médias "todas" incluem entradas que estouram o limite de 30 000 passos porque o estado salvo não as sustenta; as que fecham pacote rodam 250–350 pares, ~28–47 µs na 14.) O C++ é 130–210× mais rápido que o Python.

**Viabilidade em tempo real.** FATO (dumps 11–14): o PATH1 do dump tem, **por VSync**, 65 pacotes GIF / 53 387 qwords (11), 452 / 60 434 (12), 470 / 61 880 (13) e **2 915 / 440 728 (14)**; os 4 VSyncs de cada dump são iguais (cena parada). HIPÓTESE (média): cada pacote PATH1 é uma execução do bloco B e custa o que as entradas que fecham pacote custam acima (36–162 µs, a mistura real de entradas é desconhecida); então o VU1 pede ~7,6 ms (11), ~73 ms (12), ~35 ms (13) e ~105 ms (14) por quadro, contra 16,7 ms de orçamento a 60 quadros por segundo e sem contar o GS. **Conclusão medida: com o interpretador atual, em uma thread, só o menu mais leve (11) cabe num quadro; os menus de personagem (12–14) não.** O interpretador serve como oráculo e para o menu leve; para os outros é preciso (a) otimizá-lo (HIPÓTESE, **não medida**: a fila de escritas pendentes e a cópia de 16 KB por execução dominam o custo; um ganho de poucas vezes é plausível), (b) recompilar estaticamente o bloco B (1868 instruções fixas) para C++ usando este interpretador como oráculo, ou (c) distribuir as execuções em várias threads (as execuções de um quadro só dependem da memória do VU1, a ordem dos XGKICK precisa ser preservada).

**O que falta para ligar o VU1 ao replay do GS**
1. **VIF1**: ler a cadeia DMA do canal 1 (TADR/QWC, tags `REF/CALL/RET`), decodificar os códigos do VIF1 (`UNPACK` nos formatos usados, `MSCAL`/`MSCNT`/`MSCALF`, `MPG`, `FLUSH*`, `STCYCL`, `STMASK`, `BASE`/`OFST`, `ITOP`) e manter TOP/ITOP e o buffer duplo. Hoje o interpretador parte de um estado já pronto (memória de dados com os dados de entrada), vindo do savestate; no replay esse estado tem que ser construído a partir do que o EE manda.
2. **Origem dos dados**: o `.gs` só tem a saída do GS (PATH1 já gerado); para alimentar o VU1 é preciso o fluxo VIF1/DMA do EE (RAM do EE e registradores), que só os savestates têm. Ligar ao replay do GS significa trocar o PATH1 do dump pelo pacote do VU1 e comparar a imagem com a do dump.
3. **GS**: uma interface no `gs_core` para entrar por PATH1 (bytes do XGKICK, com a prioridade e o mascaramento em relação ao PATH3); hoje o núcleo recebe o fluxo do dump.
4. **Estado entre execuções**: VF/VI/ACC/flags e a memória do VU1 persistem entre as chamadas (`Machine` hoje é uma execução só; é preciso uma sessão que guarde o estado e aceite a próxima entrada).
5. **Tempo**: o XGKICK real é assíncrono e o VU1 só continua depois que a transferência termina; o interpretador lê o pacote na emissão (HIPÓTESE do 6.2, nunca refutada nos 4 pares). Desempenho: ver acima.
6. **Cobertura**: só o bloco B foi conferido; fora dele ficam sem implementar as instruções da E-unit e do registrador R, `MFP`, os bits D/T e desvio dentro de slot de atraso (erro explícito, nenhuma está no bloco B). As cinco palavras inferiores tratadas como NOP (6.2) continuam HIPÓTESE.

**Próximo passo:** emular o VIF1 em C++ a partir da RAM do EE e dos registradores de um savestate (par 14: savestate imediatamente antes do quadro → UNPACK/MSCAL → pacotes do VU1 → comparar com o PATH1 do dump), e só então ligar ao `gs_core`. Em paralelo, decidir entre otimizar o interpretador e recompilar o bloco B (a medida acima mostra que é necessário para os menus 12–14).

### 6.5 Composição campo → 640x480 contra a captura do PCSX2 (6ª rodada, menu, 10/12/2026)

Ferramentas: `gs_replay --base` (lê um buffer cru, 640x224, com `--size 640x224`), a nova opção `gs_replay --weave`, `tools/gs_report.py [--weave]`. Dumps: menu principal `…193639`/`…194642`, poderes `…193717`/`…194620`, pausa `…193725` e os 47 do relatório. Classes jogo/misto/vídeo: as de `gs_menu`. Scripts de exploração ficaram fora do git (`local-data/build/ex`).

**FATO (os dois buffers).** Em todos os dumps de menu a tela exibida alterna entre as bases 11200 e 8960 (640x224, PSMCT32, `SMODE2` entrelaçado em modo frame); em cada dump um buffer é sempre o do mesmo campo (`…193639`: campo 0 → 11200, campo 1 → 8960; `…194620` e `…193725`: o contrário). A memória do PCSX2 no começo do dump mostra a base 11200 em todos, e o campo "inicial" é o do primeiro VSync invertido, então a paridade do buffer exibido é conhecida em cada dump.

**Medida: o que bate com a captura (640x480), no `…193639`, só pixels "jogo", ±8.** Um campo só, esticado (base 11200): 78,5% (deslocamento 0), 73,6% (−0,25), 65,2% (−0,5); só o 8960: 66,4% (0), 80,0% (−0,4). **Tecer** os dois (linhas do buffer exibido nas linhas de mesma paridade do campo, as do outro buffer nas demais, 448 linhas, esticar a 480 alinhado nas bordas com deslocamento −0,5): **86,8%** (−0,25: 87,0%). Paridade trocada (controle): 72,0%. Misturar (média) os dois: 70,6–78,8%. Varredura do deslocamento do weave em 4 menus: platô entre −0,5 e −0,25 (queda a −0,75 e a −0,125; jogo 193639: 76,9 / 86,8 / 87,0 / 82,6), por isso o valor físico (meia linha da grade de 448) −0,5 e não o máximo de cada dump. Resultado: **FATO** de que a imagem do jogo na captura é o weave dos dois campos, com paridade correta e deslocamento de meia linha da grade de 448 linhas (o −0,05/−0,4 por campo da 3ª rodada era a aproximação de um campo só dessa mesma meia linha).

**FATO (onde o weave piora).** O weave de dois instantes diferentes não bate com a captura onde os campos discordam. Em 27 dumps com imagem na memória inicial, fração de pixels em que os dois buffers diferem (>8, mesma linha) contra a variação do limite "inicial" com weave: correlação de Pearson **−0,906**. Com campos concordando (≤ 16%: `…193639` 10,2%, poderes 12,3%, pausa 15,5%) o limite sobe até +2,7 pontos; com 20–35% cai 2,5 a 5; com 44–86% (cenas que se movem) cai 14 a 50. No `…194642` o vídeo da captura bate 98,8% com um campo só e 91,8% com o weave (os dois campos têm quadros de vídeo de instantes diferentes) enquanto a UI melhora de 79,7 para 85,6%: a captura usa o weave onde a imagem é estática e um campo só onde se mexe. **HIPÓTESE (média, não confirmada no código do PCSX2, que não li):** o desentrelaçamento padrão do PCSX2 é adaptativo por movimento. Tentativa de imitá-lo com um detector local (buffer do outro campo fora do intervalo dos dois vizinhos do campo exibido ± T, ou longe da interpolação): o vídeo melhora (no `…194642` 91,9 → 96,6%) mas o jogo piora (86,8 → 82,5%) porque bordas finas da UI contam como movimento; não implementado.

**Antes/depois (47 dumps, ±8 oficial, VSync usado).** Com `--weave`: média 71,838 → 71,548; melhoram 19, igual 1, **pioram 27** (15 das 17 sessões antigas de `2026-12-08 23:00–23:42`, cuja referência já era outra e que são cenas de jogo, e as cenas que se mexem: `…000716` −3,5, `…000432` −2,9, `…001315` −2,2, `…000440` −2,1; os menus `…193639` −0,6 e `…194642` −0,8 pelo vídeo, não pela UI). Melhoram os estáticos: poderes `…194620` +2,8 e `…193717` +2,4, pausa `…193725` +1,5, `…193701` +1,1, `…235731` +2,1, `…235634` +2,1. Pela regra da tarefa (nenhuma porcentagem piora sem explicação; se piorar, não aplicar) **o weave não é o padrão**: fica como `--weave` (teste sintético em `tests/test_gs_replay.py`), e os números oficiais dos 47 dumps ficam idênticos aos de antes (comparado um a um). Tabela dos menus (total / jogo / fora do vídeo ±8 oficial; limite "fora do vídeo" = memória do PCSX2 composta sem desenho):

| dump | padrão: total / jogo / fora / limite fora | `--weave`: total / jogo / fora / limite fora |
|---|---|---|
| 193639 menu | 88,8 / 80,0 / 90,1 / 91,5 | 88,2 / 85,3 / 92,5 / 93,7 |
| 194642 menu (outro instante) | 72,8 / 79,4 / 77,3 / 91,2 | 71,9 / 85,2 / 78,3 / 91,3 |
| 193717 poderes | 92,1 / 92,1 / 92,1 / 92,1 | 94,5 / 94,5 / 94,5 / 94,7 |
| 194620 poderes | 91,7 / 91,7 / 91,7 / 92,4 | 94,5 / 94,5 / 94,5 / 94,7 |
| 193725 pausa | 93,3 / 93,3 / 93,3 / 92,4 | 94,8 / 94,8 / 94,8 / 95,0 |
| 193701 (jogo, não menu) | 89,8 / 89,8 / 89,8 / 92,3 | 90,9 / 90,9 / 90,9 / 92,8 |

O limite de jogo do `…193639`/`…194642` sobe de 80,0/79,7 para 85,5/85,6 (o teto "~80%" da 5ª rodada era da composição de um campo só, não do jogo). Total de 47: ver a média acima.

**Fase do VSync e deslocamento de 0,5 linha.** FATO: o campo do buffer exibido e a fase do VSync decidem a paridade do weave; com a paridade trocada o jogo cai ~15 pontos. A "alternância de 1 a 2 linhas" da UI, hipótese da 5ª rodada, é isto: cada campo é desenhado meia linha da grade de 448 abaixo do outro; nos poderes o port já repetia isso (os dois VSync usam campos opostos).

**O que fica.** (a) Detector de movimento (vídeo: campo só; UI parada: weave) que não perca bordas finas, ou usar a classe de vídeo do próprio dump para escolher por região (só vale se o port conhecer a máscara de vídeo, o que hoje só a ferramenta Python sabe). (b) O alvo do weave nas 17 sessões antigas, cuja referência está deslocada (3ª rodada). (c) Conferir o renderizador/deinterlace da gravação, que continua não verificado.
