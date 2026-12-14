# Mapa de RAM e tipos dos dados

Referência externa (mapa feito para o RetroAchievements). Endereços são virtuais do EE, os mesmos
de `D_<endereço>`. Nomes e tipos são HIPÓTESES até um verificador determinístico confirmar;
`confirmado` quer dizer só "sem ressalva na origem". Os símbolos do projeto não são renomeados.

| Arquivo | Conteúdo |
|---|---|
| `ram_map.tsv` | endereço, tipo, nome, descrição, confiança, fonte |
| `actor_layout.tsv` | campos conhecidos do ator: deslocamento, tipo, nome, descrição |
| `RELATORIO_mapeamento_2026-12-08.md` | o que foi visto em execução e no desassembly |

Os TSV são gerados; não edite à mão.

## Structs em C

| Header | Struct |
|---|---|
| [`structs/player.h`](../../decomp/include/structs/player.h) | `Player` (0xB8 bytes; `D_006C2D60[0..1]`) e `JlhHeroId` |
| [`structs/hero_actor.h`](../../decomp/include/structs/hero_actor.h) | `HeroActor` (tamanho desconhecido), `JlhPowerButton`, `JlhHeroAction` |

Os headers são curados à mão, com o nível de cada campo. O custo de energia de um poder não é fixo
(provável rank ou boost; hipótese), por isso não há constante de custo. Nenhum `.c` casado os inclui
ainda; trocar uma struct local por eles exige a prova byte a byte.

### Divergências entre o mapeamento e o código

| Onde | Mapeamento | Código | Nos headers |
|---|---|---|---|
| jogador `+0x00` | u8 (relatório, `ram_map.tsv`) | lido como palavra de 32 bits (`FUN_001caf90`, `FUN_001c87a0`, `0x1C1054`) | `s32` |
| ids de herói | 0 a 12 (complemento); "0-14" (`ram_map.tsv`) | `D_003A68A8` tem 15 entradas; 13 e 14 usam os prefixos `SG_` e `BC_` | enum 0 a 12 |
| jogador `+0x06` | u8 | `0x1C4EF8` e `0x1C4DF8` leem com sinal (`lb`) | `s8` |
| jogador `+0x14` | "vida exibida na barra" (`ram_map.tsv`, hipótese); "vida antes do último dano" (relatório) | `0x1C4690` grava ali a vida anterior ao dano; animação pelo HUD não foi conferida | `health_before_damage` |
| `0x3FB1C8` / `0x3FB1C9` | controlando a direita / esquerda; `0x1CCE68(i)` "lê a flag do jogador i" | `0x1CCE68(0)` lê `0x3FB1C8`, a flag "da direita", embora o jogador 0 seja o da esquerda | sem campo; ver abaixo |
| ator `+0x50` | u32 (`actor_layout.tsv`) | `FUN_00188fc8` lê 64 bits (`ld`) | `u64` |
| ator `+0x444` | vida (`actor_layout.tsv`) | visto num inimigo; a vida do herói está no jogador, com cópia em `ator+0x1E0` | fora de `HeroActor` |
| ator `+0x708` | último poder [D] | nenhum acesso por esse deslocamento ao ator foi identificado no asm | `last_power`, só [D] |

Hipótese para o controle (confiança média): `D_003FB1C8[i]` não é "controlando o lado i", e sim o
índice do controle atribuído ao jogador i (`0x1CCE80` passa o valor a `0x189E88`, que indexa uma
tabela de 0x38 bytes). Isso explicaria os dois rótulos. Confirmar observando os dois bytes com um e
com dois controles.

```
python decomp/tools/import_ram_map.py            # relê local-data/ra-map (--source para outra pasta)
python decomp/tools/known_prototypes.py          # regrava decomp/include/known_functions.h
python decomp/tools/known_prototypes.py --report local-data/build/tooling/data_report.txt
```

Tipos e nomes dos campos do ator, e os nomes de endereços sem nota em inglês, são curados em
`import_ram_map.py`.

No cabeçalho, por símbolo `D_`: o `extern` dos `.c` casados vale primeiro; depois o mapa; por último
a dedução pelo conteúdo (`infer_data_types.py`), só a de confiança alta, marcada `deduzido`. Um
endereço no meio de um símbolo vira campo `f<deslocamento>` de `struct Ram_D_x` (sob
`#pragma pack(1)` se o símbolo começa em endereço desalinhado). O relatório lista conflitos,
sobreposições, endereços fora de qualquer símbolo (heap), todas as deduções com a confiança e as
structs locais que podem ser o ator (apenas sugestão).
