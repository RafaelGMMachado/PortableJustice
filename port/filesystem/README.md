# port/filesystem

Caminhos do PS2 -> pastas do disco extraído, somente leitura. Código em `ps2_fs.{hpp,cpp}`; consulta por linha de comando em
`fs_tool.cpp` (nunca imprime bytes do jogo nem caminho absoluto: só tamanhos, hash FNV-1a e caminhos relativos à raiz).

Compilar: `python tools/build_port.py fs_tool`. Testes: `python -m unittest tests.test_port_filesystem`.

## Raízes (variáveis de ambiente; nenhum caminho absoluto no código)

| Dispositivo | Variável | Padrão |
|---|---|---|
| `cdrom0:` / `cdrom:` | `JLH_DISC_ROOT` | `local-data/extracted-run1` (relativo ao diretório atual) |
| `host0:` / `host:` | `JLH_HOST_ROOT` | `.` |
| `mc0:` / `mc1:` | `JLH_MC_ROOT` (pastas `mc0`/`mc1` abaixo dela) | nenhum: cartão indisponível |
| mapa de LSN (opcional) | `JLH_LSN_MAP` | layout sintético |

## Regras de caminho

Sem diferenciar maiúsculas (ASCII); `\` e `/`; sufixo `;N` opcional nos dois lados (o disco extraído guarda `SLUS_213.04;1` com o
sufixo no nome); `.` e `..` normalizados, e `..` que sai da raiz é erro; `?*"<>|:` no caminho e dispositivos como `rom0:`/`pfs0:`
são recusados. Quando dois nomes só diferem por caixa, vale o idêntico e, senão, o primeiro em ordem alfabética (determinístico).

## API

`resolve`, `file_size`, `read_file(caminho, offset, tamanho)` (leitura curta no fim do arquivo devolve o que existe),
`read_sectors(caminho, setor, quantidade)` (2048 bytes por setor, relativo ao arquivo; o último setor vem completado com zeros),
e por LSN absoluto: `search_file` (como `sceCdSearchFile`) e `read_lsn`.

## O que o censo mostra sobre leitura por LSN

- **FATO** (`docs/census/functions.json` e `docs/census/regions.tsv`): há um wrapper em `0x319368..0x319d3c` que referencia o
  caminho `cdrom0:\GAME\CUTS\%s.BIK;1` (vídeos Bink abertos **por nome**), e o trecho SDK de `0x349688` em diante cita `Libcdvd`,
  `libpad` e `SceSifrpcBind`. `docs/TARGET_IDENTITY.md`: `BOOT2 = cdrom0:\SLUS_213.04;1`.
- **FATO (ausência)**: o censo e o asm versionados não contêm nomes de `sceCdRead`/`sceCdSearchFile`/`sceOpen`, porque as funções do
  SDK estão sem nome (`FUN_xxxxxxxx`). Não há evidência no repositório de quais chamadas leem por LSN.
- **HIPÓTESE** (confiança média; confirmar identificando `sceCdSearchFile`/`sceCdRead` no trecho SDK e vendo quem as chama): o jogo
  usa a biblioteca CDVD (`Libcdvd`) para abrir por nome (`sceCdSearchFile`, que devolve LSN e tamanho) e ler por LSN
  (`sceCdRead`) arquivos grandes/pacotes, como os jogos PS2 costumam fazer. Por isso a API de setor existe.
- **Limite**: o disco extraído não traz os LSN reais (isso está na ISO, que este código não lê). O mapa de LSN é **sintético**
  (arquivos em ordem alfabética a partir do LSN 256, alinhados a setor) ou vem de um TSV `lsn<TAB>tamanho<TAB>caminho` em
  `JLH_LSN_MAP`. Enquanto o jogo só usar o LSN devolvido por `search_file`, o layout sintético basta; se usar LSN fixo no código
  ou nos dados, será preciso o TSV com os LSN reais (gerado da ISO por uma ferramenta própria, fora deste código).

## O que falta

- Escrita (cartão de memória `mc0:`/`mc1:`, `host0:`) e criação de arquivos: nada é escrito ainda; o cartão só existe se `JLH_MC_ROOT` apontar para uma pasta.
- Handles com posição (`open`/`read`/`lseek`/`close` no estilo `sceOpen`) e leitura assíncrona/`sceCdSync`, fluxo (`sceCdSt*`).
- Camadas do DVD (`sceCdLayerSearchFile`), modos do drive, tratamento de erros do disco (`sceCdGetError`).
- Gerar o TSV de LSN reais a partir da ISO.

## Depende de decisão da pessoa

- Onde fica a pasta do cartão de memória do port (`JLH_MC_ROOT`) e se o port pode escrever ali; `local-data/` é somente leitura.
