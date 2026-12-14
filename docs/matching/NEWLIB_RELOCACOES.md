# newlib: quais funções ainda em asm entram só com mapa / exceção de símbolo

Tarefa de análise (nada foi promovido). Pergunta: das 50 funções do lote `newlib-1.8.2` que continuam em
`docs/matching/skipped.tsv`, quais ficam iguais ao jogo se só os DESTINOS de relocação mudarem
(`jal`, `%hi/%lo` para outra função ou dado do jogo)?

## Resposta curta

**Só 1 das 50 entra: `malloc_extend_top` (FUN_0037ba90, 612 bytes)**, com entradas novas no
`newlib_map.tsv` **e** uma flag por função (`-DMALLOC_ALIGNMENT=16`) em `function_flags.tsv`.
Nenhuma entra "só com exceção" (`newlib_overrides.tsv`): em nenhuma o problema são apenas os destinos.
Nas outras 49 o que difere são instruções (código-fonte, versão ou código da Sony), não relocações;
mascarar os destinos não faz a diferença sumir. As 12 `asm_permanente` continuam fora.

## Como foi medido

`python decomp/tools/match_newlib.py --newlib <newlib> --elf <ELF> --work <dir> --analisar <saida.tsv>`
(modo novo, só análise; não promove nada e não altera o repositório). Para cada função de `skipped.tsv`
do lote:

1. escolhe, entre todas as funções compiladas do newlib (SN, `-O2 -G0`, mesmas variantes `-D` do
   `match_newlib.py`), as 3 de opcodes mais parecidos (a da `newlib_map.tsv` sempre vence no seu endereço);
2. alinha as palavras da referência com as do objeto (`difflib`; relocações têm os campos mascarados) e
   conta as **inexplicadas** = palavras que diferem fora dos campos relocados + inseridas/removidas.
   `0` significa "iguais se os destinos mudarem";
3. para cada relocação decodifica o destino que o JOGO usa e compara com `newlib_map.tsv` / exceções:
   `ok`, `difere`, `sem mapa`, `exceção`. As colunas da saída: endereço, nome, candidata, arquivo,
   inexplicadas/palavras, tamanhos, destinos que diferem.

Não há bytes do executável neste documento: só endereços, contagens e instruções descritas.
Os candidatos fracos (muitas inexplicadas) são só "o mais parecido"; o número é o veredito.

## 1. As 7 com "bytes diferem no endereço do mapa"

| Função (endereço) | Candidata | Inexpl./palavras | Resultado | Motivo |
|---|---|---|---|---|
| `vfprintf` FUN_003797b8 | `vfprintf` (vfprintf.c) | 45/51 | não entra | No jogo tem 204 bytes; no newlib 1.8.2 é um invólucro de 48 bytes. O jogo faz, inline, um laço que lê o formato procurando `%` (`lb` + comparação com 0x25) antes de chamar o formatador: código a mais. |
| `std` FUN_0037dd88 | `std` (findfp.c) | 1/23 | não entra | Única diferença: o newlib faz mais um `sw $zero,0x14($a0)` (campo `_bf._size`); o jogo não. Os destinos seriam `__sread/__swrite/__sseek/__sclose` = FUN_00375de8/e50/ed0/f38 (todos da newlib, sem mapa hoje). Versão do newlib/código diferente: um store. |
| `_malloc_r` FUN_0037bcf8 | `_malloc_r` (mallocr.c, `-DDEFINE_MALLOC`) | 259/460 (193/460 com `-DMALLOC_ALIGNMENT=16`) | não entra | Tamanho 1840 x 1628 (1644 com a flag). Com alinhamento 16 sobem as constantes (`+19`, `<32`, `~15`), mas sobram ~190 palavras de diferença estrutural (ordem, registradores, trechos a mais). |
| `__svfscanf` FUN_00375f58 | `__svfscanf` (vfscanf.c) | 166/708 | não entra | 2832 x 2768 bytes; o prólogo/frame já difere (salvamento de registradores e tamanho da pilha): alocação de registradores/versão, não destinos. |
| `__srefill` FUN_00375ab8 | `__srefill` (refill.c) | 12/90 | não entra | Um registrador diferente em +0x5c, 2 palavras a mais no jogo em +0xb0/+0xb4 e os desvios deslocados: pequena diferença de código (360 x 380 bytes). |
| `__malloc_lock` FUN_003770c0 | `__malloc_lock` (mlock.c) | 23/24 | não entra | No newlib é um corpo vazio (8 bytes). O jogo tem 96 bytes: contador de recursão em D_003B0AA4 e chamadas `SignalSema`/semáforo D_003AD700 da Sony. Código da Sony. |
| `__malloc_unlock` FUN_00377120 | `__malloc_unlock` (mlock.c) | 15/16 | não entra | Idem: 64 bytes com `SignalSema`; o newlib tem 8. |

## 2. As 31 "nenhuma função compilada reproduz os bytes"

Resultado nas 31: **uma entra** (`malloc_extend_top`); as outras 30 não entram.

### Entra: `malloc_extend_top` FUN_0037ba90

- Candidata: `malloc_extend_top` (libc/stdlib/mallocr.c). Com as flags de hoje: 7/153 inexplicadas (não bate).
  Com `-DINTERNAL_NEWLIB -DDEFINE_MALLOC -DMALLOC_ALIGNMENT=16`: **0/153, bytes mascarados iguais**
  (612 bytes; comparação feita com `probe.compare`, a mesma do `match_newlib.py`).
- O jogo usa `MALLOC_ALIGNMENT` 16 (o padrão do newlib é `SIZE_SZ*2` = 8). A flag não estraga as já promovidas:
  `_malloc_trim_r` (FUN_0037c720) e `_calloc_r` (FUN_0037f100) continuam com 0 diferenças com ela.
- Destinos decodificados (todos coincidem com o endereço do jogo; os 4 marcados precisam de entrada nova):

| Símbolo do newlib | Destino no jogo | Situação |
|---|---|---|
| `__malloc_av_`, `__malloc_sbrk_base`, `__malloc_current_mallinfo` | D_003B0AE0, D_003B0EF8, D_003B0F10 | já no mapa |
| `_sbrk_r` | FUN_0037dbb8 | já no mapa |
| `__malloc_top_pad` | D_003B0EF0 | **novo** |
| `__malloc_max_sbrked_mem` | D_003B0F00 | **novo** |
| `__malloc_max_total_mem` | D_003B0F08 | **novo** |
| `_free_r` | FUN_0037c428 | **novo** (função da newlib, ainda em asm: endereço no mapa serve; ver abaixo) |

Nenhum destino aponta para função do jogo que NÃO seja da newlib (diferente do FUN_0037de80 do `fread`).
`_free_r` (FUN_0037c428) é função da newlib que não casa (item abaixo), então fica em asm e o build a
referencia pelo nome do jogo, como já é feito com `_malloc_r` no mapa.

### Não entram (30)

"Inexpl./palavras" da melhor candidata. `sem candidata` = mais de ~50% das palavras diferem de qualquer
função do newlib; o jogo não tem código parecido com o fonte público (código da Sony ou outra versão).

| Função (endereço, bytes) | Melhor candidata | Inexpl. | Motivo |
|---|---|---|---|
| FUN_00375960 (196) | `__smakebuf` | 53/83 | sem candidata |
| FUN_00375a30 (100) | `printf`/`iprintf` | 9/25 | É o `printf` (chama FUN_003797b8 = `vfprintf`). Prólogo escalonado diferente (`sd $ra` depois) e `_impure_ptr` lido duas vezes: o `_REENT` do jogo expande diferente do newlib 1.8.2 (headers/versão). Não é destino. |
| FUN_00375c20 (164) | `sprintf`/`snprintf` | 37/41 | sem candidata |
| FUN_00376b60 (108) | `snprintf` | 17/27 | sem candidata |
| FUN_00376bd0 (16) | `abort` | 2/6 | O jogo só chama `raise` (via thunk); o `abort` do newlib chama `raise(6)` e depois `_exit(1)`. Código diferente. |
| FUN_00376be0 (156) | `atexit` | 12/39 | Bloco extra de 8 palavras em +0x48..+0x68 (ramo que mexe em `_impure_ptr+0x148`): versão/código diferente. |
| FUN_00376ce8 (80) | `_sbrk_r` | 14/20 | sem candidata parecida (o jogo faz mais chamadas) |
| FUN_00376d38 (72) | `cleanup_glue` | 9/18 | sem candidata |
| FUN_00376d80 (828) | `_strtoul_r`/`print_e` | ~250/207 | sem candidata |
| FUN_00378d18 (124) | `ecvtf` | 22/31 | sem candidata |
| FUN_00378da0 (196) | `_gets_r` | 45/49 | sem candidata |
| FUN_00378eb8 (116) | `strstr` | 5/29 | O jogo tem 2 `nop` no início do laço externo (+0x20/+0x24, alinhamento 16); o objeto do newlib não. Sem destinos envolvidos; flags `-falign-loops`/`-falign-jumps` não existem no cc1 da SN. Diferença de flag/versão do compilador. |
| FUN_00378f30 (52) | `__sigtramp`/`ffs` | 12/13 | sem candidata |
| FUN_00378f68 (108) | `strxfrm` | 33/27 | sem candidata |
| FUN_00378fd8 (120) | `strspn` | 39/30 | sem candidata |
| FUN_00379050 (156) | `asctime_r` | 37/39 | sem candidata |
| FUN_003790f0 (1468) | `validate_structure` | 532/367 | sem candidata |
| FUN_003796b0 (264) | `ecvtbuf` | 86/81 | sem candidata |
| FUN_0037aa80 (264) | `ecvtbuf` | 86/81 | sem candidata (tamanho igual ao FUN_003796b0) |
| FUN_00379888 (4164) | `_vfiprintf_r` | 938/1041 | sem candidata (89% das palavras diferem) |
| FUN_0037ab88 (3844) | `_vfiprintf_r` | 954/961 | sem candidata |
| FUN_0037a8d0 (432) | `_pow5mult` | 118/108 | sem candidata |
| FUN_0037c428 (756) | `_free_r` (`-DDEFINE_FREE`) | 12/189 | Mesmo tamanho (756), mas 12 palavras diferem em +0x88..+0xac: o jogo compara `trim_threshold` com um `ld` de 64 bits e `dsll32/dsrl32`; o objeto não. Tipo/versão do fonte, não destino. Segunda mais próxima da lista. |
| FUN_0037cb58 (236) | `strncat`/`memset` | 77/77 | sem candidata |
| FUN_0037cc48 (492) | `_raise_r` | 128/123 | sem candidata |
| FUN_0037ce38 (1092) | `localtime_r` | 327/273 | sem candidata |
| FUN_0037d280 (1556) | `_vfiprintf_r` | 798/725 | sem candidata |
| FUN_0037d898 (424) | `__submore` | 104/106 | sem candidata |
| FUN_0037de80 (48) | `bzero` | 9/12 | É a cópia byte a byte que o `fread` chama no lugar do `memcpy` (override existente); não é `bzero`. Sem candidata. |
| FUN_0037dfc8 (404) | `ungetc` | 13/101 | Mesmo tamanho (404). Bloco extra a partir de +0xcc (carrega um ponteiro para literal em rodata + chamada): código a mais do jogo (depuração/Sony). |

## 3. As 12 `asm_permanente` (FUN_003749b0 … FUN_003756a0)

Continuam fora. Conferido no `decomp/asm/cod/000000.s`: todas as 12 usam MMI de 128 bits (`lq`/`sq`,
`pcpyld`/`pcpyud`, `pand`, `pnor`, `psubb`...) e, no melhor caso, 19/37 palavras diferem da candidata do
newlib (memcmp/memcpy/memset/str*): reescritas da Sony, não fonte do newlib.

## Totais e próximo passo

- Entram: **1 função** (`malloc_extend_top`, 612 bytes) = 0 só com mapa, 0 só com exceção, 1 com mapa + flag por função.
- Não entram: 49 (12 `asm_permanente`, 2 código da Sony, 35 por código/versão/flags diferentes, a maioria sem candidata).
- Vale notar: o newlib do jogo parece ser outra versão/configuração do 1.8.2 em vários pontos (`_REENT`,
  `std`, `atexit`, `abort`, `ungetc`, `_free_r`): estas são hipóteses; confirmar exigiria outra versão do fonte.

### Tarefa de promoção recomendada (lista exata)

1. `decomp/config/newlib_map.tsv` (acrescentar):
   ```
   __malloc_top_pad	0x003b0ef0	D_003B0EF0
   __malloc_max_sbrked_mem	0x003b0f00	D_003B0F00
   __malloc_max_total_mem	0x003b0f08	D_003B0F08
   _free_r	0x0037c428	FUN_0037c428
   ```
2. `decomp/config/function_flags.tsv`:
   `FUN_0037ba90	-O2 -G0 -DINTERNAL_NEWLIB -DDEFINE_MALLOC -DMALLOC_ALIGNMENT=16`
3. `decomp/src/functions.tsv`: `FUN_0037ba90 0x0037ba90 0x0037bcf4 ../../third_party/newlib-1.8.2/libc/stdlib/mallocr.c::malloc_extend_top`
   (o `match_newlib.py --apply --only libc/stdlib/mallocr.c` faz isso se o `VARIANTS` ganhar
   `-DMALLOC_ALIGNMENT=16`; ou editar à mão), mais a linha em `docs/census/` regenerada pelo `census.py`.
4. Não mexer em `newlib_overrides.tsv`. Gates: SHA-256 do build relocável, censo, propagação e os dois
   deslocamentos (a única mudança de código é uma função de 612 bytes; o `-DMALLOC_ALIGNMENT=16` só vale para ela).

Antes de promover, rodar o build: este relatório é hipótese até o SHA-256 bater.
