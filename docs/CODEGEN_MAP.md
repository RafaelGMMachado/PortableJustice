# Mapa de codegen (Fase 7)

> **C novo:** siga também [`PORTABILITY.md`](PORTABILITY.md) (`common.h`, `s64` em vez de `long`, structs compartilhadas) e rode `python decomp/tools/check_portability.py`.

Comportamentos do toolchain fixado — SN ee-gcc **2.95.3-136** `cc1`, `-Os -G8`, regra de laço curto `loop6`, SN **ps2eeas 1.8.19** — provados byte a byte com funções reais do `SLUS_213.04`.

> Flag fixada trocada para `-Os` em 07/12; as regras anteriores (levantadas com `-O2 -G8`) continuam valendo, salvo as cinco obsoletas abaixo. Todas as funções casadas casam com `-Os`, exceto quatro que seguem com `-O2 -G8` em [`decomp/config/function_flags.tsv`](../decomp/config/function_flags.tsv): `FUN_001abf10`, `FUN_001b33e8`, `FUN_001b3410` e `func_001B6B90` (esta casada pelo permuter ainda com `-O2`).
> Os 35 `match.c` casam com `-Os`, mas cinco `contrast.c` (`goto-loop`, `goto-loop-align`, `vcall-dup-branch`, `reuse-temp`, `temp-per-store`) também passam a casar: eram efeitos do `-O2`. Essas cinco regras estão **obsoletas**, saíram do `map.tsv` (restam 30 entradas) e ficam abaixo, com as pastas, só como histórico.

**Plano B e exceções.** A primeira tentativa é sempre `-Os -G8`. Com `--function` de uma função sem exceção e sem `--flags`, o `decomp/tools/probe_compile.py` tenta `-O2 -G8` (`FALLBACK_FLAGS`) só se a flag fixada não casar, e imprime `FLAGS_USADAS: <flags>` quando casa (`--no-fallback` desliga). O build não tem plano B: uma função que só casa com `-O2` precisa da exceção em `decomp/config/function_flags.tsv`.

```
python decomp/tools/function_flags.py add <função> "-O2 -G8"   # ou: remove <função>
python decomp/tools/function_flags.py check                    # reprova exceção desnecessária ou que não casa
python decomp/tools/diff_function.py <função> <fonte> --flags="-O2 -G8"
python decomp/tools/flag_survey.py                             # regrava docs/matching/flag_survey.tsv e FLAG_SURVEY.md
```

O [mapa das flags](matching/FLAG_SURVEY.md) não delimita arquivos compilados com `-O2` (nenhuma função em C é exclusiva de `-Os`), por isso as exceções continuam por função.

Cada entrada não obsoleta tem uma linha em [`decomp/toolchain/codegen/map.tsv`](../decomp/toolchain/codegen/map.tsv):

- `match.c` casa com a função do jogo;
- `contrast.c` é a variante "natural" que **não** casa e difere só no ponto descrito. Isso prova que esse ponto é o que decide. O contraste é `-` só quando não existe variante de fonte: escolha do cc1, regra do assembler.

Reproduza com o gate independente:

```
python <orchestrator>/tools/check_codegen.py --repo . --reference <ELF de referência> --map decomp/toolchain/codegen/map.tsv --min-map 10
```

Também com `python -m unittest tests.test_phase7`, que compara com o asm do splat sem ler o ELF.

Resultado em 2026-12-05: **13 de 13 entradas aprovadas**, 3 sem contraste. A Fase 8 (lote 1) acrescentou `goto-loop` e `if-return-movn`, os dois com contraste: 15 entradas. O lote `20261205-170009-001-fase8-001019f0` acrescentou `do-while-align` e `float-arg-order`, também com contraste: 17 entradas. O lote `20261205-170009-002-fase8-00139980` acrescentou `vcall-dup-branch` (achado do permuter), com contraste: 18 entradas. O lote `20261205-170009-003-fase8-00164e08` acrescentou `if-else-order`, com contraste: 19 entradas. O lote `20261206-015208-002-fase8-0018df00` acrescentou `reuse-temp` (achado do permuter) e `guard-return-first`, os dois com contraste: 21 entradas. O lote `20261206-015208-003-fase8-001aa260` acrescentou `ptr-arith-index` (achado do permuter), `or-of-flags`, `temp-per-store` (achado do permuter) e `ne-and-return`, todos com contraste: 25 entradas. O lote `20261206-154452-002-fase8-00278430` acrescentou `small-array-address` e `negative-slti`, com contraste: 27 entradas. O lote `20261207-035030-002-fase8-00144098` acrescentou `goto-loop-align` e `empty-do-barrier`, com contraste.
Resultado em 2026-12-05: **13 de 13 entradas aprovadas**, 3 sem contraste. A Fase 8 (lote 1) acrescentou `goto-loop` e `if-return-movn`, os dois com contraste: 15 entradas. O lote `20261205-170009-001-fase8-001019f0` acrescentou `do-while-align` e `float-arg-order`, também com contraste: 17 entradas. O lote `20261205-170009-002-fase8-00139980` acrescentou `vcall-dup-branch` (achado do permuter), com contraste: 18 entradas. O lote `20261205-170009-003-fase8-00164e08` acrescentou `if-else-order`, com contraste: 19 entradas. O lote `20261206-015208-002-fase8-0018df00` acrescentou `reuse-temp` (achado do permuter) e `guard-return-first`, os dois com contraste: 21 entradas. O lote `20261206-015208-003-fase8-001aa260` acrescentou `ptr-arith-index` (achado do permuter), `or-of-flags`, `temp-per-store` (achado do permuter) e `ne-and-return`, todos com contraste: 25 entradas. O lote `20261206-154452-002-fase8-00278430` acrescentou `small-array-address` e `negative-slti`, com contraste: 27 entradas. O lote `20261207-035030-001-fase8-001311a0` acrescentou `ctor-base-args`, com contraste.

## Bibliotecas com outro toolchain (0x0036CA68–0x00380B78)

Sondagens de 07/12; a libc foi promovida em seguida (a libm e a libgcc2 não).

| Faixa | Biblioteca | Toolchain | Situação |
|---|---|---|---|
| 0x0036CA68–0x003749A0 | libm (fdlibm) | Sony 2.9 `-O2 -G0` (binário Linux, WSL); perfil `sony-2.9-991111-01` (abaixo) | pendente; `FUN_0036e610` em C |
| 0x003749A0–0x0037F1C0 | libc, fonte newlib 1.8.2 sem edição | SN 2.95.x `-O2 -G0` (`-Os` e `-G8` não casam) | 53 funções (10.708 bytes) em C; 52 em asm (`matching/skipped.tsv`, lote `newlib-1.8.2`) |
| 0x0037F1C0–0x00380B78 | libgcc2 | — | fora do escopo |

`mem*`/`str*` em 0x003749B0–0x00375878 usam MMI e ficam em asm. No build, uma linha de `functions.tsv` com fonte `arquivo.c::símbolo` usa `-O2 -G0` por padrão (regra por fonte de terceiros; `function_flags.tsv` pode excetuar) e os nomes do jogo vêm de `decomp/config/newlib_map.tsv` (`símbolo endereço nome`).

O que o fonte de terceiros exigiu para casar (detalhes em `decomp/tools/match_newlib.py` e `relocatable_c.py`):

- O driver SN predefine `__LONG_MAX__` (`long` de 64 bits), mas não `__INT_MAX__`: o build passa `-D__INT_MAX__=2147483647`. Não existe `__builtin_va_list`; o `va_list` é `char *` com espaços de 8 bytes (shim).
- `mallocr.c` é compilado uma vez por `-DDEFINE_*` (com `-DINTERNAL_NEWLIB`), como no Makefile do newlib; a variante usada fica em `function_flags.tsv`.
- Laço com `.p2align 3` faz o `ps2eeas` completar a seção até 8 bytes. Como o preenchimento já está no assembly do jogo, a seção do objeto é aparada ao tamanho da função (sem isso, a imagem cresce).
- O `splat` rotulou só `_ctype_ + 1` (`D_003F5A81`): o mapa usa `D_003F5A81-1`, e a soma com o deslocamento é resolvida antes do `ps2eeas`, que não aceita `rótulo-1+1` em `%hi`/`%lo`.
- Os `_xxx_r` de `reent` têm bytes iguais entre si; quem desempata é o destino do `jal`.

## Resumo

| id | Para obter | Escreva | Prova |
|---|---|---|---|
| `ra-sd-ld` | `sd $ra` / `ld $ra` | qualquer função não-folha; o cc1 2.95.3-136 decide | `FUN_00100608` |
| `loop6-padding` | `nop`s antes do desvio de um laço curto | nada no C; o build aplica a regra | `FUN_002fe240` |
| `sqrtf-name` | raiz quadrada: `sqrt.s` + `jal FUN_0036e610` para negativo | `sqrtf(x)`, declarada `extern f32 sqrtf(f32);` (nunca `FUN_0036e610` nem asm label); o build troca o alvo do `jal` | `FUN_00113170` |
| `fdiv-block-start` | 2 `nop`s antes de `div.s`/`sqrt.s` no começo de um bloco | nada no C; o build aplica a regra | `FUN_00109f40` |
| `move-daddu` | `daddu rd,rs,$zero` | cópia de variável; o ps2eeas codifica `move` assim | `FUN_001328d8` |
| `gp-extern-first` | `%gp_rel(...)($gp)` fora de delay slot | `asm(".extern D_x, <tamanho>");` antes da função | `FUN_001714e8` |
| `gp-delay-slot` | `lui`/`%lo` e `%gp_rel` só no delay slot | `extern` comum, **sem** `.extern` antecipado | `FUN_0019b7f0` |
| `int-param` | `beq $v0,$a0` sem extensão do argumento | parâmetro `int`, não `char` | `FUN_0019b7f0` |
| `plain-char-signed` | `lb` | `char` (tem sinal); `unsigned char` dá `lbu` | `FUN_0010a650` |
| `short-signed` | `lh` | `short`; `unsigned short` dá `lhu` | `FUN_0010a5e8` |
| `float-literal-f` | `lui $at` / `mtc1` / `mul.s` | literal `0.25f` | `FUN_0017ea30` |
| `mult-three-operand` | `mult rd,rs,rt` | `p + i` com elemento de 0x30 bytes, ou `i * 48` | `FUN_0017d7f0` |
| `ctor-returns-this` | `daddu $v0,$s0,$zero` antes do epílogo | construtor que devolve `self` | `FUN_001328d8` |
| `vtable-address` | `lui`/`addiu %lo(D_x)` para vtable | `extern char D_x[];` e `self->vt = D_x;` | `FUN_00326e38` |
| `const-in-register` | `addiu $v1,$zero,K` + `slt` reg-reg + `bnel` com a store no delay slot | `int max = K; if (*p > max) *p = max;` | `FUN_0016b408` (achado do permuter) |
| `goto-loop` | laço com `mult` e `lui`/`%lo` dentro do corpo, índice crescente comparado com `slt` | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: laço com `goto` (`if (n > 0) { L: ...; i++; if (i < n) goto L; }`) | `FUN_00100ef8` |
| `if-return-movn` | `addiu $a0,$zero,1` + `movn $a0,$zero,$v0` | `if (x) return 0; return 1;` (não `x == 0`) | `FUN_00100520` |
| `do-while-align` | `nop` antes da cabeça do laço (alinhada em 8) e contador crescente | `if (n > 0) do { ... } while (i < n);` | `func_00102B78` |
| `float-arg-order` | ordem dos `cvt.s.w` para `$f12`/`$f13` | protótipo com os `float` antes do `int` | `FUN_001034c0` |
| `vcall-dup-branch` | chamada virtual g++ com objeto em `$v1` e vtable/`fn` em `$v0` | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: `if (o->vt) return CALL; else return CALL;` com a mesma chamada nos dois ramos | `FUN_00139980` (achado do permuter) |
| `if-else-order` | `bnez` para o bloco de `x != 0`, com o bloco de `x == 0` logo depois do desvio | `if (!x) A; else B;` (o ramo que vem primeiro no jogo é o `then`) | `FUN_00169c58` |
| `reuse-temp` | uma única temporária (`$v1`) nas duas cópias de palavra | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: `int t = s->a; o->a = t; t = s->b; o->b = t;` | `FUN_001a7560` (achado do permuter) |
| `guard-return-first` | `beqz` para o `return 0` no fim, com o cálculo logo depois do desvio | `if (i >= 4) return 0; return base + i * K;` | `func_001A84C0` |
| `ptr-arith-index` | `mult`/`lui`/`%lo` com constante em `$v1` e endereço em `$v0` num acesso `tabela[i].campo` | `(D + i)->campo`, não `D[i].campo` | `FUN_001c02a8` (achado do permuter) |
| `or-of-flags` | dois desvios seguidos e `daddu $v0,$v1,$zero` no fim | `return A \|\| B;` | `FUN_001b3538` |
| `temp-per-store` | recarga de `o->q` sempre em `$v0` em cinco stores seguidos | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: `t = o->q; t->b = 0;` em dois dos cinco stores | `FUN_001df700` (achado do permuter) |
| `ne-and-return` | `addiu $v0,$zero,1` no delay slot do segundo `bne` | `if (b != 2 && b != 0x12) return 1; return 0;` | `func_001DDB80` |
| `small-array-address` | `lui`/`addiu`/`jr`/`nop` (16 bytes) num getter de endereço | `extern char D_x[8];` (tamanho conhecido ≤ 8), não `D_x[]` | `func_00278528` |
| `negative-slti` | `slti $v0,$v0,0` num teste de sinal de `short` | `if (x < 0) return 1; return 0;`, não `return x < 0;` | `FUN_00296c18` |
| `ptr-minmax-clamp` | valores de um clamp na pilha, `movz` escolhendo entre endereços | `min`/`max` inline que devolvem **ponteiro** | `FUN_001111e0` |
| `goto-loop-align` | `lui` da tabela antes de um `nop` e repetido no delay slot do desvio para trás | **obsoleta com -Os (07/12)**, a forma simples já casa; com `-O2`: laço com `goto` + `do { } while (0);` vazio depois do rótulo | `FUN_00166640` |
| `empty-do-barrier` | cargas e stores de globais estritamente na ordem, só `$f0`/`$v0` | temporária reutilizada + `do { } while (0);` | `FUN_00166428` |

| `ctor-base-args` | `sq $s0` / `sq $s1` / `daddu $s0,$a0` no prólogo de um construtor | passe o 2º argumento também ao construtor base | `FUN_0013a220` |
| `volatile-store-order` | `sw` da vtable antes das cargas e contas seguintes | `*(char * volatile *)&o->vt = D_x;` | `FUN_001f32a0` |
| `inline-address-arg` | `addiu $a0,$sp,N` direto na 1ª chamada e registrador salvo só a partir da 2ª | inicialize o local por uma função `static inline` (construtor) | `FUN_001caf90` |
| `bool-mask-ne` | `andi $v0,$v0,0x100` + `sltu $v0,$zero,$v0` ao devolver um bit de flag | `int m = r & 0x100; return m != 0;` (não `return (r & 0x100) != 0;`, que vira `sra` + `andi 1`) | `FUN_002ca670` |
| `struct-copy-local` | `ldl`/`ldr`/`lw` da pilha e `sdl`/`sdr`/`sw` no objeto, depois dos stores de outros campos | zere um local struct (função `static inline`) e atribua `o->campo = t;` | `FUN_002eb990` |
| `store-order-fpu` | `sw`, `sw` e só depois `swc1` no delay slot do `jr` | escreva os stores na ordem `f24 = 5; f6C = max(...); f70 = 1;` | `FUN_001977c8` |
| `field-ptr-store` | `sw` do resultado, recarga do global e `sw` do carimbo, nessa ordem | `s32 *r = &c->result; *r = f(...);` (não `c->result = f(...)`) | `FUN_00177090` |
| `null-get-else` | resultado de `FUN_0025a298` direto em `$v0`, `move $v0,$zero` no delay slot do `beqz` | `if (!*h) q = 0; else q = get(h);` (não `q = 0; if (*h) q = get(h);`) | `FUN_002a0f28` |
| `minmax-inline-asm` | `min.s`/`max.s` num clamp de `float` | `asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b))` inline, com `-Os -G8` | `FUN_00197080` |
| `s64-bit-set` | `ld`/`or`/`sd` com `sllv` de 32 bits num vetor de bits | `s64 D[]` (`long` no EE, via `common.h`) e `D[i / 32] \|= 1 << (i & 0x1F);` | `FUN_001197e0` |
| `select-if-ge` | `slti`/`movz` escolhendo entre dois endereços de tabela na pilha | `if (a0 >= 127) p = &t[0]; else p = &t[1];`, não o ternário `a0 < 127 ? ...` (sai como `slt` com 126) | `FUN_0017e9c8` |
| `nested-if-chain` | cadeia `bgez`/`slt` no delay slot, com `c = 1` / `c = -1` / cmp | `if (mid < 0) c = 1; else if (last < mid) c = -1; else c = cmp;`, não `c = -1` com `if` aninhado dentro do else | `FUN_00175c30` |
| `local-init-memset` | três `sw $zero` num vetor local (sem `jal memset`) | `v.x = 0; v.y = 0; v.z = 0;`, não `V3 v = {0.0f, 0.0f, 0.0f};` | `FUN_00188d68` |

## Entradas

### `ra-sd-ld` — `$ra` salvo com `sd`/`ld`

- **Regra:** funções não-folha salvam `$ra` com `sd $ra,0($sp)` e restauram com `ld $ra,0($sp)`. Só o cc1 **2.95.3-136** faz isso. Os builds 2.95.2-273a/274 e 2.95.3-107/114 usam `sq`/`lq` (Fase 4).
- **Assembly:** `addiu $sp,$sp,-0x10` / `sd $ra,0x0($sp)` ... `ld $ra,0x0($sp)` / `jr $ra` / `addiu $sp,$sp,0x10`.
- **Prova:** `FUN_00100608`, o wrapper de inicialização estática `FUN_001005c0(1, 0xFFFF)`, propagado a 266 cópias.
- **Contraste:** `-` (é a escolha do cc1, não do C).

### `loop6-padding` — laços curtos completados até 6 instruções

- **Regra:** um laço com menos de 6 instruções, contando o desvio e o delay slot, recebe `nop`s logo antes do desvio. O assembler do jogo fazia isso. `decomp/tools/probe_compile.py` e o build emulam a regra antes do ps2eeas 1.8.19.
- **Assembly:** o laço `lw $v1,0($v1)` + `bnez` + delay slot de `FUN_002fe240` sai com 3 `nop`s antes do `bnez`.
- **Prova:** `FUN_002fe240`.
- **Contraste:** `-` (regra do assembler; o mesmo C sem a regra não casa, mas a diferença está no montador, não na fonte).
- **Limitação da emulação (`FUN_00117e68`, `FUN_001a5ff8`):** `pad_short_loops` não conta o `nop` que o montador põe no delay slot de um `jal` em modo reorder dentro do laço, e acrescenta um `nop` que o jogo não tem (no `do { f(); i--; g(); } while (i >= 0);` e no `for (;;)` com duas chamadas; 5 e 1 diferenças). Saída no C, sob `#ifdef __mips__`: `asm volatile(".set noreorder")` antes da chamada e `asm volatile("nop\n\t.set reorder")` depois. O `asm` é barreira para o escalonador: o que deve ir ao delay slot do `jal` anterior (o `i--`) precisa estar antes dele no C (com o `for` comum, 5). Correção na ferramenta ainda não feita.

### `move-daddu` — cópia de registro

- **Regra:** o `move rd,rs` do cc1 vira `daddu rd,rs,$zero` no ps2eeas. O GAS moderno o codificaria como `or`. Não é preciso nada no C.
- **Assembly:** `daddu $s0,$a0,$zero` no delay slot do `jal`, e `daddu $v0,$s0,$zero` no retorno.
- **Prova:** `FUN_001328d8`.
- **Contraste:** `-`.

### `gp-extern-first` — `%gp_rel` exige `.extern` antes do uso

- **Fato observado:** o cc1 nunca escreve `%gp_rel`. Ele emite `lw $2,D_x`, `la $4,D_x` e `s.s $f0,D_x` como macros e põe a lista `.extern D_x,4` no **fim** do `.s`. O ps2eeas 1.8.19 é de passada única: em modo macro ele só usa `$gp` se o `.extern sym,tamanho` já foi visto. Sem isso, expande para `lui` + `%lo`. `-G 8` na linha do ps2eeas não muda nada; teste em `tests/test_phase7.py::test_early_extern_controls_gp_rel`.
- **Regra:** quando o jogo usa `%gp_rel` fora de delay slot, declare cada símbolo também com `asm(".extern D_x, <tamanho>");` no topo do arquivo, antes da função. O tamanho deve ser ≤ 8.
- **Assembly:** com o `.extern`, `addiu $a0,$gp,%gp_rel(D_003FAD78)` e `swc1 $f0,%gp_rel(D_003FAD7C)($gp)`. Sem ele, cada acesso vira `lui` + `%lo` e a função passa de 22 para 25 palavras.
- **Prova:** `FUN_001714e8`, o inicializador estático "constrói objeto + dois floats 48.0f/84.0f, ou destrói com 2". A família twin-0042 tem 18 cópias, propagadas.
- **Hipótese:** o jogo foi montado com um ps2eeas que via os `.extern` antes do uso: duas passadas, ou um driver que os antecipava. Confiança média. A Fase 4 já indicava um ps2eeas intermediário por causa da regra `loop6`.

### `gp-delay-slot` — `%gp_rel` só no delay slot

- **Fato observado:** dentro de `.set nomacro` (delay slot preenchido pelo cc1), o ps2eeas não pode expandir para duas instruções e usa `%gp_rel` mesmo sem `.extern`. Fora dele usa `lui`/`%lo`.
- **Regra:** se a mesma variável aparece com `lui`/`%lo` e com `%gp_rel` só no delay slot, **não** declare `.extern` antecipado.
- **Assembly:** `lui $v0,%hi(D_003FAFE2)` / `lb $v0,%lo(D_003FAFE2)($v0)` / `beq $v0,$a0,...` / `lbu $v1,%gp_rel(D_003FAFE2)($gp)` (delay slot) / `sb` com `lui $at` + `%lo`.
- **Prova:** `FUN_0019b7f0` (`if (D2 != a) { D3 = D2; D2 = a; }`).
- **Contraste:** o mesmo C com `asm(".extern ...")` dá 7 palavras, todas em `%gp_rel`; o jogo tem 10.

### `int-param` — argumento estreito declarado `int`

- **Regra:** quando o argumento é comparado direto (`beq $v0,$a0`) com um valor estendido, declare o parâmetro como `int`. O chamador já o estendeu.
- **Assembly:** com `char a`, o cc1 reestende `$a0` (`sll $a0,$a0,24` / `sra $a0,$a0,24`) antes da comparação, e a função passa de 10 para 11 palavras.
- **Prova:** `FUN_0019b7f0`.

### `plain-char-signed` — `char` tem sinal

- **Regra:** `char` simples tem sinal neste cc1 e é carregado com `lb`. `unsigned char` usa `lbu`.
- **Assembly:** `jr $ra` / `lb $v0,0xF1($a0)` no delay slot; o contraste troca por `lbu`.
- **Prova:** `FUN_0010a650` (getter de campo).

### `short-signed` — `short` / `unsigned short`

- **Regra:** `short` carrega com `lh`; `unsigned short` com `lhu`.
- **Assembly:** `jr $ra` / `lh $v0,0x64($a0)`; o contraste dá `lhu`.
- **Prova:** `FUN_0010a5e8`.

### `float-literal-f` — `float` na FPU só com literal `f`

- **Regra:** escreva os literais de ponto flutuante com sufixo `f`. A constante sai como `lui $at,<metade alta>` / `mtc1 $at,$f0` (+ `nop`) e a conta em `mul.s`. Com `0.25` (double), o cc1 promove para double e chama as rotinas de soft-float: 15 palavras em vez de 7, com `jal`.
- **Assembly:** `lui $at,(0x3E800000 >> 16)` / `mtc1 $at,$f0` / `nop` / `mul.s $f12,$f12,$f0` / `swc1 $f12,%gp_rel(...)($gp)` ×2.
- **Prova:** `FUN_0017ea30`. As stores usam `%gp_rel` fora do delay slot, então usam também `gp-extern-first`.

### `mult-three-operand` — multiplicação por constante

- **Regra:** o índice de um elemento de 0x30 bytes (`(struct Item *)base + i`) vira o `mult rd,rs,rt` de 3 operandos do R5900, com a constante em registro (`addiu $v1,$zero,0x30`). O cc1 não decompõe em shifts. A multiplicação por 16 (potência de 2) vira `sll`.
- **Assembly:** `addiu $v1,$zero,0x30` (delay slot) / `sll $v0,$v0,4` / `mult $v1,$a1,$v1` / `addu`.
- **Prova:** `FUN_0017d7f0`.
- **Contraste:** escrever `(i << 5) + (i << 4)` gera `sll`/`addu`, 12 palavras em vez de 10.

### `ctor-returns-this` — construtor devolve `this`

- **Regra:** construtores no estilo g++ 2.95 devolvem `this`. Declare o retorno como ponteiro e termine com `return self;`. O registro salvo `$s0` usa `sq`/`lq` (128 bits); só `$ra` usa `sd`/`ld`.
- **Assembly:** `sq $s0,0x10($sp)` / `sd $ra,0x0($sp)` / `jal base_ctor` / `daddu $s0,$a0,$zero` ... `daddu $v0,$s0,$zero` ... `lq $s0` / `ld $ra`.
- **Prova:** `FUN_001328d8` (família twin-0024, 3 cópias, propagada).
- **Contraste:** a versão `void` perde o `daddu $v0,$s0,$zero` e o agendamento muda (15 palavras).

### `vtable-address` — vtables como `extern char D_x[]`

- **Regra:** a vtable entra como **endereço**. Declare `extern char D_x[];` e atribua `self->vt = D_x;`. Uma declaração `extern void *D_x;` faz o cc1 **carregar** o conteúdo (`lw`).
- **Assembly:** `lui $v0,%hi(D_003C7990)` / `addiu $v0,$v0,%lo(D_003C7990)`. O contraste tem `lw $v0,%lo(...)($v0)`.
- **Prova:** `FUN_00326e38`, o modelo de destrutor com `delete` da Fase 6, que inclui a ordem `vt = own; call(self); vt = base; if (flags & 1) delete(self);`.

### `const-in-register` — constante comparada e gravada

- **Regra (achada pelo permuter):** quando o jogo carrega a constante num registro (`addiu $v1,$zero,0xF`), compara registro com registro (`slt $v0,$v1,$v0`) e põe a store no delay slot de um `bnel`, a fonte passa a constante por uma variável `int`: `int max = 15; if (*p > max) *p = max;`. Com o literal direto, o cc1 gera `slti`/`bnez` e a store fora do delay slot.
- **Assembly:** `lh $v0,0($a0)` / `addiu $v1,$zero,0xF` / `slt $v0,$v1,$v0` / `bnel $v0,$zero,L` / `sh $v1,0($a0)` / `L: jr $ra` / `nop`.
- **Prova:** `FUN_0016b408`; histórico em `decomp/toolchain/permuter/FUN_0016b408/`.

### `goto-loop` — laço que o otimizador de laços não vê

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (laço com `for`) já casa `FUN_00100ef8`; não é preciso `goto`. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** em `FUN_00100ef8`, o jogo mantém dentro do laço `addiu $v1,$zero,0xB8` / `lui $v0,%hi(D_006C2D60)` / `mult $v1,$a1,$v1` / `addiu %lo` / `addiu $a1,$a1,1` / `slt` / `addu` / `bnez` com o `sw $zero,0x44($v0)` no delay slot. Não há redução de força nem código invariante movido para fora do laço.
- **Regra:** o `loop.c` do cc1 2.95 só otimiza laços marcados por `for`/`while`/`do` (notas `LOOP_BEG`/`LOOP_END`). Quando o corpo do laço do jogo recalcula o endereço a cada passada, escreva o laço com `goto`: `int n = D; int i = 0; if (n > 0) { again: a[i].f = 0; i++; if (i < n) goto again; }`.
- **Prova:** `FUN_00100ef8` (15 palavras).
- **Contraste:** o mesmo laço com `for` sai com contador decrescente, endereço somando `0xB8` a cada passada e `lui`/`%lo` fora do laço: 14 palavras.
- **Hipótese:** o fonte original pode ter sido uma macro ou laço escrito à mão com `goto`. Também pode ter sido compilado com o otimizador de laços desligado nessa unidade. Confiança baixa sobre a forma original; a regra só garante os bytes.

### `if-return-movn` — booleano por `if/return`

- **Regra:** `if (x) return 0; return 1;` (ou `int r = 1; if (x) r = 0; return r;` com `x` calculado depois da chamada) vira `addiu $a0,$zero,1` / `movn $a0,$zero,$v0` / `daddu $v0,$a0,$zero`. A expressão `return x == 0;` (ou `!x`) dá `sltu $v0,$v0,1`, duas palavras a menos.
- **Prova:** `FUN_00100520` (15 palavras).
- **Contraste:** `return (FUN_00188fc8(key) & o->f58) == 0;` dá 13 palavras.
- **Cuidado:** se `r = 1` for atribuído antes de uma chamada, o cc1 guarda `r` em `$s1` (salvo com `sq`/`lq`) e a função cresce para 17 palavras.

### `do-while-align` — cabeça de laço alinhada em 8 bytes

- **Fato observado:** o cc1 2.95.3-136 escreve `.p2align 3` antes do rótulo de todo laço que ele reconhece (`for`, `while`, `do`). Se a cabeça cai fora de um múltiplo de 8, o montador põe um `nop` antes dela. No asm do splat, 3.946 dos 4.222 desvios para trás saltam para um endereço alinhado em 8; em 1.886 deles a instrução anterior ao alvo é um `nop`.
- **Regra:** quando o laço do jogo tem esse `nop` antes da cabeça e o contador cresce, escreva `if (n > 0) do { i++; } while (i < n);`. Com `for`/`while`, o cc1 inverte o contador para decrescente. Com `goto` (regra `goto-loop`), o cc1 não vê laço e não alinha.
- **Assembly:** `blez $a0` / `daddu $v1,$zero,$zero` / `addiu $v1,$v1,1` / `nop` / cabeça: `slt` + 3 `nop` (regra `loop6`) / `bnez` / `addiu $v1,$v1,1` no delay slot.
- **Prova:** `func_00102B78` (família twin-0015, 3 cópias, propagada).
- **Contraste:** a mesma forma com `goto` dá 13 palavras, sem o `nop` de alinhamento. O jogo tem 14.
- **Cuidado (levantado com `-O2`; `goto-loop` está obsoleta com `-Os`):** `goto-loop` valia quando o corpo do laço tinha código invariante que o jogo **não** tira do laço. Se a cabeça do laço do `goto` cair alinhada por acaso, as duas formas podem casar (`func_00102D28`).

### `float-arg-order` — ordem das conversões de argumentos `float`

- **Regra:** no EABI do R5900, argumentos `float` vão para `$f12`, `$f13`... e argumentos inteiros para `$a0`, `$a1`..., cada grupo na sua ordem. Mudar a posição do `int` no protótipo não muda nenhum registro. Muda a ordem em que o cc1 calcula os argumentos, da direita para a esquerda. Quando o jogo converte primeiro o valor de `$f12`, os `float` vêm antes do `int` no protótipo.
- **Assembly:** `lwc1 $f12,4($a1)` / `cvt.s.w $f12,$f12` / `lwc1 $f13,8($a1)` / `cvt.s.w $f13,$f13` / `jal` / `lw $a0,0xC($a1)` no delay slot.
- **Prova:** `FUN_001034c0`.
- **Contraste:** `FUN_00196c40(int, float, float)` dá as mesmas 12 palavras, mas converte `$f13` antes de `$f12`: 4 palavras diferem.

### `vcall-dup-branch` — chamada virtual g++ com a alocação do jogo

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (a chamada direta, sem `if/else`) já casa `FUN_00139980`; não duplique os ramos. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** os *thunks* de chamada virtual do jogo (entrada de vtable de 8 bytes `{ short delta; short index; fn }`, chamada `fn((char *)o + delta, ...)`) copiam o objeto para `$v1` (`daddu $v1,$a1,$zero`) e usam `$v0` para a vtable e para `fn`. A chamada escrita de forma direta sai com as mesmas 12 instruções e o mesmo agendamento, mas com o objeto em `$a2` e a vtable em `$v1`.
- **Regra (achada pelo permuter, `FUN_00139980`, 12 s):** repita a mesma chamada nos dois ramos de um `if/else` sobre `o->vt`: `if (o->vt) return o->vt[k].fn((char *)o + o->vt[k].delta, arg); else return /* igual */;`. O cc1 funde os ramos idênticos (nenhum teste é emitido), mas a alocação de registros passa a ser a do jogo.
- **Assembly:** `addiu $sp,-0x10` / `daddu $v1,$a1,$zero` / `sd $ra` / `daddu $a1,$a0,$zero` / `lw $v0,8($v1)` / `lh $a0,8k($v0)` / `lw $v0,8k+4($v0)` / `jalr $v0` / `addu $a0,$v1,$a0` no delay slot.
- **Prova:** `FUN_00139980`. Com a mesma forma casaram `FUN_00139bd8`, `FUN_0013bc00`, `FUN_0013f770`, `FUN_0013faf0` e os 7 thunks pulados no lote `20261205-170009-001-fase8-001019f0` (`FUN_0011ba08`, `FUN_0011dcf8`, `FUN_0011e9a0`, `FUN_0011fe08`, `FUN_00120a40`, `FUN_00121dd0` e `FUN_001333c0`, este com o objeto vindo de `FUN_0025a298(this + 4)->x830`).
- **Contraste:** a chamada simples, sem `if/else`: 5 palavras diferem (`$a2`/`$v1` no lugar de `$v1`/`$v0`).
- **Fora das chamadas virtuais:** o permuter achou o mesmo truque em `FUN_00147e10` (leitura `volatile` de `D_004D5B78+8` que deixa o valor em `$v0`): `if (&D) D.c; else D.c;` põe endereço e valor em `$v0`; a leitura simples usa `$v1`. Com `-Os` (07/12) a leitura simples já casa.
- **Cuidado:** o mecanismo exato não está explicado (provavelmente a ordem dos pseudo-registros criados para os dois ramos). O truque **não** resolveu as diferenças `$v0`/`$v1` de `FUN_0014f820`, `FUN_0015e6d8` e `FUN_0015e718` (as variantes com ramos iguais pioram).

### `if-else-order` — ordem dos ramos de um `if/else`

- **Regra:** o cc1 põe o bloco `then` logo depois do desvio condicional e o `else` no alvo. A ordem dos ramos na fonte decide o sentido do desvio (`beqz` ou `bnez`) e qual store fica em cada delay slot. Quando o jogo cai primeiro no ramo de `x == 0`, escreva `if (!x) ... else ...`.
- **Assembly:** `bnez $a0,L` / `addiu $v0,$zero,0x80` (delay slot) / `jr $ra` / `sw $zero,%gp_rel(D_003F78C0)($gp)` / `L: jr $ra` / `sw $v0,%gp_rel(D_003F78C0)($gp)`.
- **Prova:** `FUN_00169c58`. A mesma ideia (retorno antecipado no ramo nulo: `if (p == 0) return 0;`) casou `FUN_001748d8`.
- **Contraste:** `if (on) D = 0x80; else D = 0;` dá `beqz` e as stores trocadas: 3 palavras diferem.

### `reuse-temp` — uma temporária reutilizada na cópia de palavras

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (`o->a = s->a; o->b = s->b;`) já casa `FUN_001a7560`. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** em `FUN_001a7560` o jogo copia duas palavras de `*s` para `*o` usando só `$v1` (`lw $v1,0($a1)` / `sw $v1,0($a0)` / `lw $v1,4($a1)` / `sw $v1,4($a0)`).
- **Regra (achada pelo permuter, 2 s):** escreva a cópia com uma única variável: `int t = s->a; o->a = t; t = s->b; o->b = t;`. Sem a variável, o cc1 usa `$a2` para a primeira palavra e `$v1` para a segunda.
- **Prova:** `FUN_001a7560` (6 palavras).
- **Contraste:** `o->a = s->a; o->b = s->b;` dá 2 palavras diferentes.
- **Cuidado:** a variante com duas variáveis (`int a = ..; int b = ..;`) também dá 2 palavras diferentes; precisa ser a mesma variável reatribuída. Isso reabre a nota abaixo sobre `FUN_00172018`/`FUN_001726d8` (não testado nelas).

### `guard-return-first` — guarda de faixa com retorno antecipado

- **Regra:** quando o jogo testa o intervalo com `sltiu` + `beqz` para um `return 0` no fim e calcula o resultado logo depois do desvio, escreva `if (i >= 4) return 0; return base + (i * K + C);`. A forma `if (i < 4) return ...; return 0;` põe o `return 0` primeiro e inverte o desvio. A soma `i * K + C` entre parênteses reproduz a ordem `mult` / `addiu` / `addu`.
- **Assembly:** `sltiu $v0,$a1,4` / `beqz $v0,L` / `addiu $v0,$zero,0x82` (delay) / `mult $v0,$a1,$v0` / `addiu $v0,$v0,0xF14` / `jr $ra` / `addu $v0,$a0,$v0` / `L: jr $ra` / `daddu $v0,$zero,$zero`.
- **Prova:** `func_001A84C0` (9 palavras).
- **Contraste:** `if (i < 4) return ...; return 0;` dá 6 palavras diferentes.

### `ptr-arith-index` — índice de tabela como aritmética de ponteiro

- **Fato observado:** em `FUN_001c02a8` o jogo carrega `addiu $v1,$zero,0x78` e o `lui`/`addiu` da tabela em `$v0`, multiplica em `$a0` e grava `sb $a1,2($a0)`. Com `D[i].b2 = v` o cc1 gera as mesmas instruções com os registros trocados.
- **Regra (achada pelo permuter, 6 s):** escreva `(D + i)->campo`. A árvore de expressão passa a somar o endereço da tabela depois do `mult`, e a alocação de registros é a do jogo. Também casou `FUN_001c0210` (`(D + i)->b1 & 0xF`).
- **Prova:** `FUN_001c02a8` (7 palavras).
- **Contraste:** `D[i].b2 = v;` dá 2 palavras diferentes.
- **Cuidado:** não resolve os *getters* da mesma tabela (`FUN_001cd490`, `FUN_001ccca8`, `FUN_001aa800`, `FUN_001cd120`): ali o jogo soma o endereço da tabela em `$v0` e lê com `lw $v0,off($v0)`, e o cc1 soma em `$a0`. Ficaram a 2 palavras e foram pulados.

### `or-of-flags` — OU de dois bytes de flag

- **Regra:** `return A || B;` com `A` e `B` bytes em `$gp` dá `lb`/`bnez` (com `daddu $v1,$zero,$zero` no delay slot), `lb`/`beqz` com `nop` e `daddu $v0,$v1,$zero` no fim. É preciso o `.extern` antecipado (regra `gp-extern-first`), porque nenhum `lb` cai em delay slot.
- **Prova:** `FUN_001b3538` (9 palavras). Lido de trás para a frente, o jogo parece `A == 0 && B != 0`, mas essa forma não casa (ver contraste).
- **Contraste:** `if (!A) { if (B) r = 1; } return r;` vira `sltu` e dá 7 palavras.

### `temp-per-store` — temporário em alguns dos stores recarregados

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (os cinco stores diretos) já casa `FUN_001df700`. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** `o->q->a = 0; ... o->q->e = 0;` recarrega `o->q` a cada store (os stores podem sobrescrever `o->q`). O jogo usa só `$v0` nas cinco recargas; o cc1 alterna `$v0`/`$v1`.
- **Regra (achada pelo permuter, que chegou à pontuação 10 com temporários em `b` e `e`; completada à mão):** `t = o->q; t->b = 0;` e `t = o->q; t->d = 0;` nos stores 2 e 4. Dos 32 subconjuntos de stores com temporário, 13 casam, entre eles `{b, d}` e `{b, d, e}`.
- **Prova:** `FUN_001df700` (11 palavras).
- **Contraste:** os cinco stores diretos dão 2 palavras diferentes (`$v1` na 2ª e na 4ª recarga).

### `ne-and-return` — retorno 0/1 para dois valores

- **Regra:** `if (b != 2 && b != 0x12) return 1; return 0;` põe o `addiu $v0,$zero,1` no delay slot do segundo `bne` e o `daddu $v0,$zero,$zero` do retorno 0 logo depois. `return (b == 2 || b == 0x12) ? 0 : 1;` e `if (b == 2 || ...) return 0; return 1;` dão `nop` extra e outro layout (9 palavras contra 8).
- **Prova:** `func_001DDB80` (8 palavras).
- **Contraste:** `if (b == 2 || b == 0x12) return 0; return 1;`.

### `small-array-address` — getter de endereço com tamanho conhecido

- **Regra:** `extern char D_x[8];` (tamanho ≤ 8, small-data) faz o cc1 usar a macro `la`, que expande em duas palavras e deixa o delay slot do `jr` em `nop`: `lui $v0,%hi` / `addiu $v0,$v0,%lo` / `jr $ra` / `nop` (16 bytes). Com `extern char D_x[];` (tamanho desconhecido) o cc1 escreve `lui`/`%lo` explícitos e põe o `addiu` no delay slot (12 bytes).
- **Prova:** `func_00278528` (família twin-0113: 21 cópias casadas à mão na faixa e 52 propagadas).
- **Contraste:** `D_x[]` dá 3 palavras em vez de 4.

### `negative-slti` — teste de sinal

- **Regra:** `return o->s312 < 0;` vira `srl $v0,$v0,31`. O jogo tem `slti $v0,$v0,0`, que sai de `if (o->s312 < 0) return 1; return 0;`.
- **Prova:** `FUN_00296c18` (3 palavras).
- **Contraste:** `return x < 0;` difere na terceira palavra.

### `ptr-minmax-clamp` — clamp com `movz` entre endereços na pilha

- **Fato observado:** `FUN_001111e0` grava `v`, `0` e `5` na pilha, escolhe um **endereço** com `movz` duas vezes e relê o valor.
- **Regra:** escreva o clamp com `min`/`max` inline que devolvem ponteiro: `v = *pmin(pmax(&v, &lo), &hi);`. É a forma que `std::min`/`std::max` por referência geram.
- **Prova:** `FUN_001111e0` (32 palavras).
- **Contraste:** `if (v < 0) v = 0; if (v > 5) v = 5;` mantém o valor em registrador e não usa a pilha.

### `goto-loop-align` — laço não otimizado, mas alinhado

- **Obsoleta com -Os (07/12): o contraste também bate; era efeito do -O2.** Com `-Os` a forma simples (o mesmo corpo com `do/while`) já casa `FUN_00166640`; não é preciso `goto` nem o laço vazio. O texto abaixo descreve o comportamento com `-O2`.
- **Fato observado:** em `FUN_00166640` o jogo recalcula `addiu %lo` dentro do laço (nada vai para registrador salvo), e a cabeça do laço está alinhada em 8 com um `nop` antes dela.
- **Regra:** escreva o laço com `goto` (regra `goto-loop`) e ponha `do { } while (0);` logo depois do rótulo. O laço vazio deixa o `.p2align 3` na cabeça sem fazer o `loop.c` ver o laço inteiro.
- **Prova:** `FUN_00166640` (26 palavras). A mesma forma casou `FUN_00148358`. `FUN_001484b0` e `FUN_00166820` (esta com o no-op `i++; i--;` antes da chamada) casam no `diff_function.py`, mas ficaram puladas: com tamanho `0x7c`, o `.p2align 3` arredonda a seção do objeto C para `0x80` e o SHA do build falha.
- **Contraste:** o mesmo corpo com `do/while` move o endereço da tabela para `$s1` e muda o quadro de pilha (22 palavras diferem).

### `empty-do-barrier` — `do { } while (0);` como barreira de agendamento

- **Regra:** quando o jogo faz cópias campo → global estritamente na ordem, use uma temporária por tipo (regra `reuse-temp`) e um `do { } while (0);` onde o agendador ainda adiantaria a carga seguinte.
- **Prova:** `FUN_00166428` (21 palavras).
- **Contraste:** sem o laço vazio, a carga de `$f0` seguinte sobe para antes do store anterior (6 palavras diferem).
### `ctor-base-args` — argumentos repassados ao construtor base

- **Fato observado:** em `FUN_0013a220` o prólogo é `sq $s0` / `sq $s1` / `daddu $s0,$a0,$zero` / `sd $ra` / `jal FUN_0011b358` com `daddu $s1,$a1,$zero` no delay slot.
- **Regra:** declare o construtor base com o segundo parâmetro e chame `FUN_0011b358(self, a1);`. O argumento já está em `$a1`, então nenhuma instrução é acrescentada; muda só a ordem do prólogo.
- **Prova:** `FUN_0013a220` (23 palavras).
- **Contraste:** `FUN_0011b358(self);` difere em 2 palavras (`daddu $s0` antes de `sq $s1`).
- **Hipótese:** o construtor base original recebe esse argumento (confiança média; confirmar na própria `FUN_0011b358`).

### `result-if-else` — resultado em variável nos dois ramos

- **Regra:** quando o jogo faz `beqz` para o bloco que zera `$v0`, com a segunda chamada logo depois do desvio, escreva `int r; if (f()) r = g(); else r = 0; return r;`.
- **Prova:** `FUN_00186448` (28 palavras); a mesma forma casou `FUN_001864b8`, `FUN_001865c8`, `FUN_00186638`, `FUN_001866a8` e `FUN_001867b8` (lote `20261207-052637-002-fase8-00179788`).
- **Contraste:** `if (f()) return g(); return 0;` dá `bne` e põe o zero primeiro (27 palavras).

### `scalar-alias-reload` — recarga depois de store em global

- **Fato observado:** em `FUN_00182690` o jogo relê o primeiro campo do nó (`lw $v0,0($a0)`) depois de gravar o global `D_003FAF60`.
- **Regra:** acesse esse campo como escalar, `*(struct N **)n`. O cc1 2.95 supõe que um global escalar em endereço fixo não se sobrepõe a um membro de struct em endereço variável.
- **Prova:** `FUN_00182690` (25 palavras).
- **Contraste:** com `n->next` o valor é reaproveitado do registrador e a função fica menor.

## Observações que ainda não viraram entrada

- **Duas formas de achados do permuter sem entrada (lote `20261206-015208-002-fase8-0018df00`):** `FUN_0019e4a0` só casou com uma temporária `int new_var = o->w304; e->c48 = new_var;` (sem ela o cc1 estreita o `lw` de 32 bits para `lbu` porque só o byte baixo é gravado); `FUN_001929a8` só casou com `do { new_var = -1; o->x10 = new_var; } while (0);` para o segundo `-1`. Sem contraste isolado ainda, por isso não viraram entradas.
- **Chamadas virtuais com objeto vindo de uma chamada ou com muitos argumentos:** `FUN_0019d108`, `FUN_0019d150` e `FUN_001a9f50` (objeto devolvido em `$v0`) ficam a 2 palavras (`fn` em `$a2` contra `$v1`); `FUN_001a9280` a 4. `vcall-dup-branch` piora todas (testar `o->vt` ou `o` duplica o código); permuter 4 min sem melhora.

- **Array de tamanho conhecido vira small-data (lote `20261205-170009-003-fase8-00164e08`):** com `extern unsigned char D_x[];` (tamanho desconhecido) o cc1 escreve `lui`/`%lo` explícitos; com `D_x[2]` (≤ 8 bytes) ele usa a macro `la` e, com `.extern`, o ps2eeas gera `addiu $v0,$gp,%gp_rel(D_x)`. O inverso também vale: declarar `extern int D_x[];` e ler `D_x[0]` força `lui`/`lw` mesmo em `.sdata` (usado em `FUN_0016d0b8`, que ficou a 2 palavras). Ainda sem função casada que prove o ponto, por isso não virou entrada.
- **Registro único `$v0` em cópias sequenciais:** `FUN_00172018` e `FUN_001726d8` copiam 4 valores usando só `$v0`, sem intercalar; o cc1 alterna `$v0`/`$v1`. `volatile` reproduz a ordem, mas não a alocação; um temporário único é desfeito pela propagação de cópias. Causa em aberto.

- **`cvt.w.s` aparece como `.word` no splat:** o spimdisasm não decodifica `cvt.w.s` do R5900 e emite `.word 0x46000064  # cvt.w.s $f1, $f0`. Leia o comentário da linha. `(int)` de um `float` sai como `cvt.w.s` + `mfc1 $v0`. Casados assim no lote `20261205-170009-001-fase8-001019f0`: `FUN_001085f8` e `func_001022A8`.
- **Ordem das stores no fim de um bloco:** em `FUN_0010a600`, `o->x80 = 0; o->x90 = 0;` sai na ordem inversa. A fonte que casa escreve `x90` primeiro. É o mesmo efeito de `FUN_0017ea30`, mas `FUN_001328d8` mostra que nem sempre a ordem importa.
- **`$v0` em vez de `$v1` para um campo lido depois de uma store (achado do permuter):** em `FUN_00109e68`, `o->fa0[i] = v; if (i == o->cur) ...` lê `o->cur` em `$v1`; o jogo usa `$v0`. O no-op `o++; o--;` entre a store e a leitura dá os bytes do jogo. O mesmo truque casou a função irmã `FUN_00109e30` sem rodar o permuter. Não serviu para as chamadas virtuais abaixo nem para `func_0011BA38`. Ainda não há contraste que explique o mecanismo, então não virou entrada. Com `-Os` (07/12) a forma simples já casa `FUN_00109e68`: o no-op era efeito do `-O2`.
- **Chamada virtual no estilo g++ 2.95:** a entrada da vtable tem 8 bytes, `{ short delta; short index; fn }`. A chamada é `fn((char *)o + delta, ...)`. Os 6 *thunks* `FUN_0011ba08`, `FUN_0011dcf8`, `FUN_0011e9a0`, `FUN_0011fe08`, `FUN_00120a40` e `FUN_00121dd0` têm a forma certa, mas a alocação de registros do cc1 é outra: `$a2`/`$v1` em vez de `$v1`/`$v0`. Ficaram pulados no lote 2, com o melhor resultado do permuter em 2 palavras. **Resolvido** no lote `20261205-170009-002-fase8-00139980` pela entrada `vcall-dup-branch`: todos casam com o `cc1` em C. A entrada ficou obsoleta com `-Os` (07/12): a chamada direta já casa `FUN_00139980`; os outros thunks não foram retestados na forma direta.

- **Ordem de stores para globais diferentes:** em `FUN_0017ea30`, `D_003F7D38 = x; D_003F7D34 = x;` sai na ordem inversa, e a fonte que casa escreve `D_003F7D34` primeiro. As comparações que mascaram campos de relocação (`probe_compile.py`, `check_codegen.py`) **não veem** troca de símbolos `%gp_rel`. Na primeira tentativa desta fase, o build completo falhou no SHA por isso, em 2 palavras. Desde esta fase, `decomp/tools/diff_function.py` confere os símbolos de `%hi`/`%lo`/`%gp_rel`/`jal` no deslocamento certo dentro da função; antes, o índice usava o offset de arquivo e a conferência nunca acontecia. Use sempre o `diff_function.py` antes de listar uma função.
- O agendador do cc1 reordena stores independentes: em `FUN_001328d8`, `flags |= 1; vt = ...` e a ordem inversa geram os mesmos bytes. Não use a ordem das stores como evidência da ordem no fonte.
- Com uma variável de resultado e `if/else` (`r = cond ? p : q`), o cc1 2.95.3-136 usa `movz`/`movn` do R5900, não desvios. `FUN_002bcdc0` mostra que o jogo às vezes tem desvio nessa forma; a causa ainda está em aberto (ver `docs/PERMUTER.md`).
- **`diff_function.py` não vê o preenchimento da seção (lote `20261207-031139-001-fase8-00100000`):** um laço `for`/`while` emite `.p2align 3`, e a seção da função passa a ter tamanho múltiplo de 8. Se o tamanho original não for múltiplo de 8 (`FUN_001034f0`, 0x74), o `diff_function.py` aprova, mas o build ganha bytes e o SHA falha. Quando a cabeça do laço já cai alinhada sem `nop`, escreva o laço com `goto`. **Tratado na ferramenta (07/12):** o `relocatable_c.py` mantém o `.p2align` (o `nop` interno), apara o preenchimento do fim da seção e recusa seção com tamanho diferente de `fim - início`; o contorno com `goto` deixa de ser necessário.

### `inline-ctor-this` — struct local inicializada por um "construtor" inline

- **Fato observado:** em `FUN_00173028` o jogo grava o primeiro `float` com `swc1 $f0,0x10($sp)`, põe `addiu $v0,$sp,0x10` e grava os outros dois por `$v0`; o mesmo registro vai para `$a0`.
- **Regra:** inicialize a struct por uma função `static inline` que recebe o ponteiro (`set(&v, x, y, z)`), como um construtor C++ inline.
- **Prova:** `FUN_00173028` (32 palavras).
- **Contraste:** `v.x = ...; v.y = ...; v.z = ...;` direto não casa (31 palavras, stores por `$sp`).

### `varargs-next-arg` — ponteiro de argumentos variáveis

- **Fato observado:** `FUN_00196698` salva `$a2`..`$t3` em `0x60($sp)`..`0x88($sp)` e passa `addiu $a3,$sp,0x60` adiante.
- **Regra:** declare a função com `...` e calcule `(char *)__builtin_next_arg(fmt) - 0x30`, em que `0x30` é 8 bytes por registrador inteiro não nomeado (8 menos os 2 nomeados). Não precisa de `#include`.
- **Prova:** `FUN_00196698` (29 palavras).
- **Contraste:** `__builtin_next_arg(fmt)` puro passa `$sp+0x90`: 1 palavra difere.

### `do-while-call-args` — ordem dos argumentos depois de stores pelo mesmo registrador

- **Fato observado:** em `FUN_001ca648` o jogo faz `sw $v0,0x110($a0)`, `addiu $a0,$a0,0xA8`, `jal FUN_00108588` e deixa `addiu $a1,$zero,0x4` no delay slot.
- **Regra:** envolva a chamada em `do { FUN_00108588(o->sub, 4); } while (0);`.
- **Prova:** `FUN_001ca648` (27 palavras); a mesma forma casa `FUN_001ca520` e `FUN_001ca6b8`.
- **Contraste:** a chamada direta põe o `li $a1` antes do `jal` e o `addiu $a0` no delay slot: 2 palavras diferem.
### `volatile-store-order` — store que não pode ser adiada

- **Fato observado:** em `FUN_001f32a0` o jogo grava a vtable (`sw $v0,0x8($s0)`) antes de `mul.s` e da carga de `D_003F736C`; a store comum é empurrada para depois pelo agendador.
- **Regra:** escreva só essa store como `volatile`: `*(char * volatile *)&o->vt = D_x;`. Em `FUN_001e6860` foi preciso marcar também o global lido em seguida como `volatile`. O `do { } while (0);` (regra `empty-do-barrier`) não serviu em `FUN_001e6860`: gerou uma palavra a mais.
- **Prova:** `FUN_001f32a0` (32 palavras).
- **Contraste:** a store sem `volatile` difere em várias palavras.
- **Hipótese:** o fonte original provavelmente não usava `volatile`; a regra só garante os bytes. Confiança baixa sobre a forma original.

### `inline-address-arg` — endereço de local inicializado por "construtor" inline

- **Fato observado:** em `FUN_001caf90` o jogo calcula `addiu $a0,$sp,0x10` direto para o `memset` da matriz e só depois da chamada seguinte guarda o endereço em `$s2`.
- **Regra:** faça a primeira chamada por uma função `static inline` que recebe o ponteiro (`clear_mtx(&mtx)`).
- **Prova:** `FUN_001caf90` (252 palavras).
- **Contraste:** `FUN_00374bec(&mtx, 0, sizeof(mtx));` direto guarda o endereço em `$s1` antes do `memset`: 11 palavras diferem.

### `bool-mask-ne` — bit de flag devolvido como 0/1

- **Fato observado:** em `FUN_002ca670` o retorno de uma chamada virtual (`$v0`) sai como `andi $v0,$v0,0x100` + `sltu $v0,$zero,$v0`.
- **Regra:** guarde o AND numa variável `int m = r & 0x100;` e devolva `m != 0`.
- **Prova:** `FUN_002ca670` (22 palavras).
- **Contraste:** `return (r & 0x100) != 0;` vira extração por deslocamento (`sra` + `andi $v0,$v0,1`): 5 palavras diferem. A forma `x = 0; if (r & 0x100) x = 1;` também casa.

### `struct-copy-local` — cópia de struct de 3 words do local para o campo

- **Fato observado:** em `FUN_002eb990` três `sw $zero` na pilha, os stores de dois campos do objeto, e só depois `ldl`/`ldr`/`lw` da pilha com `sdl`/`sdr`/`sw` em `0x568($s0)`.
- **Regra:** `struct V t; vzero(&t); ...; o->campo = t;`, com `vzero` `static inline`.
- **Prova:** `FUN_002eb990` (22 palavras).
- **Contraste:** zerar `o->campo` direto gera só três `sw $zero` no objeto.

### `store-order-fpu` — store FPU depois dos stores inteiros

- **Fato observado:** em `FUN_001977c8` os dois `sw` saem antes do `swc1` do `max.s`, que fica no delay slot do `jr`.
- **Regra:** escreva `f24 = 5; f6C = max(..); f70 = 1;`. Com `f24 = 5; f70 = 1; f6C = max(..)` o agendador sobe o `swc1` (3 palavras diferem).
- **Prova:** `FUN_001977c8` (8 palavras).

### `field-ptr-store` — resultado gravado por ponteiro para o campo

- **Fato observado:** em `FUN_00177090` o jogo grava o resultado da chamada, relê o global do carimbo (`lw $v0,%gp_rel`) e só então grava o carimbo.
- **Regra:** `s32 *r = &c->result; if (c->stamp != G) { *r = f(c->a, c->b, 1); c->stamp = G; }`. Parente de `scalar-alias-reload`, mas aqui o ponteiro local impede que o cc1 suba a recarga antes do store.
- **Prova:** `FUN_00177090` (19 palavras).
- **Contraste:** `c->result = f(...)` direto sobe o `lw` do global antes do `sw` (3 palavras diferem). Um `asm("")` entre os dois também casa, mas é o recurso de último caso (C23).

### `null-get-else` — handle nulo ou `get`

- **Fato observado:** em `FUN_002a0f28` o `move $v0,$zero` cai no delay slot do `beqz` e o resultado do `FUN_0025a298` fica em `$v0`, sem cópia.
- **Regra:** `if (!*h) q = 0; else q = get(h);`. Também casou `FUN_002a0cb0`.
- **Prova:** `FUN_002a0f28` (15 palavras).
- **Contraste:** `q = 0; if (*h) q = get(h);` aloca `q` em `$v1` e copia o resultado (`move $v1,$v0`): 4 palavras diferem.

### `minmax-inline-asm` — clamp de `float` com `min.s`/`max.s`

- **Fato observado:** `FUN_00197080` clampa em `[1.0, 12288.0]` com `min.s` e `max.s`.
- **Regra:** funções `static inline` com `asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b))` (e `max.s`), com `-Os -G8` e **sem** `-ffast-math` (ver C11). Casou também `FUN_001970a8`, `FUN_001e96e8` e `FUN_0017ea88`.
- **Prova:** `FUN_00197080` (10 palavras).
- **Contraste:** o ternário `x < K ? x : K` gera desvios e `c.lt.s`.

### `s64-bit-set` — bit num vetor de `s64`

- **Fato observado:** em `FUN_001197e0`, `ld`/`or`/`sd` sobre palavras de 8 bytes com `1 << n` calculado em 32 bits (`sllv`).
- **Regra:** `#include "../include/common.h"` (no EE `s64` é `long`) e `D[i / 32] |= 1 << (i & 0x1F);`. Com `long long` o cc1 recusa o `|=` ("unsupported wide integer operation"). O `.c` de `decomp/src` usa o `common.h`; o `match.c` aqui repete os typedefs.
- **Prova:** `FUN_001197e0` (16 palavras).
- **Contraste:** `-` (a forma `long long` nem compila).

### `select-if-ge` — select entre dois endereços (`movz`) com `>=`

- **Fato observado:** em `FUN_0017e9c8` (`max(0, min(a0, 127))` com uma tabela de 3 words na pilha), o original testa `slti $v0,$a0,127` e usa `movz` nesse resultado. Com o ternário `a0 < 127 ? &t[1] : &t[0]` o cc1 reescreve a comparação como `126 < a0` (`slt`) e o resultado difere em 10 palavras; com `if (a0 >= 127) p = &t[0]; else p = &t[1];` casa (16 palavras, 0 diferenças).
- **Regra:** escreva a comparação de select como `>=` em if/else, não como `<` no ternário.
- **Prova:** `FUN_0017e9c8`. Global de saída via `asm(".extern D_003F7D28, 4");` cai em gp, como no original.
- **Contraste:** `decomp/toolchain/codegen/select-if-ge/contrast.c` (o ternário; não casa).

### `nested-if-chain` — cadeia de `if` numa busca binária

- **Fato observado:** o rascunho do m2c negava a condição (`if (!(mid >= 0)) c = 1; else { c = -1; if (last >= mid) c = cmp(); }`) e dava 7 diferenças. O original faz `bgez` com o `slt last,mid` no delay slot e `li c,1` antes do `b`: a forma em cadeia é o que o cc1 emite.
- **Regra:** `if (mid < 0) c = 1; else if (last < mid) c = -1; else c = cmp(...);`.
- **Prova:** `FUN_00175c30` (63 instruções, 0 diferenças, o portão de portabilidade passa).
- **Contraste:** `decomp/toolchain/codegen/nested-if-chain/contrast.c` (o rascunho do m2c; não casa).

### `local-init-memset` — inicialização de agregado local

- **Fato observado:** `FUN_00188d68` zera o `Vec3` local com três `sw $zero`. Com `V3 v = {0.0f, 0.0f, 0.0f};` o cc1 emite `jal memset`.
- **Regra:** para três `sw $zero` seguidos num local, atribua campo a campo (direto ou por uma `static inline`).
- **Prova:** `FUN_00188d68` (50 palavras).
- **Contraste:** `decomp/toolchain/codegen/local-init-memset/contrast.c` (o inicializador; não casa).
- **Caso inverso, sem contraste isolado:** `char nome[32] = "NONE";` gera cópia desalinhada dos 5 bytes (`lwl`/`lwr` + `lb`) e `memset` (`FUN_00374bec`) nos 27 restantes. Visto em `FUN_001ad6f8` (473/473 no `probe_compile`, ainda não casada).

### `void-return-sched` — tipo de retorno de uma chamada e a ordem das stores anteriores

- **Fato observado:** na `FUN_00150380`, as stores do sub-objeto em +88 vêm antes de `FUN_0025a200(self + 148, 0)`. Com `FUN_0025a200` declarada como retornando `s32`, `sh a1,16(v0)` sai cinco instruções depois de `sh a1,24(v0)`; no jogo, as duas saem quase juntas.
- **Regra:** quando só sobra ordem de stores ou de `move`, testar `void`/não-`void` em cada chamada próxima, inclusive nas que vêm depois. O `v0` definido pela chamada muda as dependências e o desempate do `sched`. Mesmo efeito da `FUN_00259790` (memset). Detalhes em C68.
- **Prova:** `FUN_00150380` (185 instruções).
- **Contraste:** `decomp/toolchain/codegen/void-return-sched/contrast.c` (igual, com retorno `s32`; 2 diferenças).

## Observações do lote 12/12/2026 (sem entrada)

Medidas em `-Os -G8`, sem entrada própria porque não casam ou porque o ganho não foi provado por um `contrast.c`:

- **Ponteiro→int reprova o portão:** `(s32) D_x` como argumento vira `pointer-to-int-cast`. Passe o endereço com protótipo `void *` (`FUN_00184030`, 14 diferenças, portão passa). Regra de `PORTABILITY.md`, não de codegen.
- **Barreira de memória entre stores:** `asm volatile("" : : : "memory");` entre stores de campos impede o agendador de subir loads acima dos stores (`FUN_001726d8`: 14 → 4). O último store continua em `gp` no lugar de `lui`, e isso não foi resolvido. É um hack: retestar sem ele no fim.
- **Global `lui` no load e gp no store:** o original mistura os dois modos no mesmo símbolo (`FUN_0015ead0`: lê por `lui $at`, grava por `%gp_rel`). Com `.extern` tudo vira gp; sem ele tudo vira `lui`. Nenhuma das duas formas casou.
- **Array versus escalar no lote 12/12:** declarar `FUN_001726d8` com `extern u16 D_x[]` piorou (14 → 18). A regra `extern-array-global` vale para `FUN_003949c0`, então a escolha depende da função: não generalize.
- **Ponteiro local de singleton:** `p = &D;` local, usado nas chamadas e no retorno, reduz de 18 para 9 em `FUN_0038e5a8`; o original guarda o endereço em `s0` porque sobrevive às chamadas.
- **Laço com junção única:** o original calcula `idx = (idx + 1) & 0x1FF` num bloco comum antes do teste (`goto loop`). Calcular `next` no topo do laço não casa (`FUN_00184030`: 52 → 26 com a junção).

## Padrões da FUN_0018b7e0 (09/12/2026, casada à mão, 317/317)

Provas: `FUN_0018b7e0` (`local-data/manual/FUN_0018b7e0.sugestao2.c`), mais `FUN_00381d78`, `FUN_0016a1e8` e `FUN_001ccca8` nos itens P1 e P6. Lista de funções onde testar: [`matching/CANDIDATOS_PADROES.md`](matching/CANDIDATOS_PADROES.md). Ainda sem `contrast.c` isolado, por isso ficam fora do `map.tsv`.

- **P1 — global relido a cada acesso:** declare a lista como campo de struct (`typedef struct { Block *free; } Pool; extern Pool D_x;`) e deixe o vizinho como escalar separado (`extern u16 D_y;`). Assim o global sai por `lui/%lo` e é relido, como no jogo. Sem `asm(".extern X, 4")` o global sai por `gp` só em delay slot e por `lui` fora dele: declare só os que o jogo acessa por `gp` fora do delay slot. Base fora do sdata (`FUN_00381d78`, `D_003FC0D8`): sem o asm.
- **P2 — vetor 2D por ponteiro de bloco:** `blk = D_x[bloco]; q = &blk[g->used++];` em vez de `D_x[bloco][g->used++]`.
- **P3 — ordem dos loads da mesma struct:** `((s32 *)e)[2]` no lugar de `e->count` evitou o load sair antes do de `group` (que era `*(s32 *)e`). Quando dois loads da mesma struct saem trocados, mude o tipo de acesso de um deles.
- **P4 — campos float em escalares antes do `if`:** `vx/vy/vz` copiados antes do ramo; dentro do ramo, `nz` separado e `frames * 32` inteiro.
- **P5 — troca de registradores float entre variáveis:** vem da prioridade do global alloc, `floor_log2(refs) * refs / live_length`. O `sched1` roda antes da alocação, então reordenar instruções no C **não** muda o live length; o que muda é o número de referências. Duas saídas: (a) reaproveitar a variável como temporária (achado do permuter, deixa 2 palavras); (b) uma referência a mais que não gera instrução, `asm("" : : "f"(vz));` no início da função. Foi (b) que casou a `FUN_0018b7e0` (hoje a macro `JLH_KEEP_REG(v)` no topo do arquivo), e o permuter, mesmo com o Fable, não achou a forma sem o truque. O `asm` perto do uso atrapalha o `sched`/delay slot: ponha no início. Usar só quando nada mais casa, com comentário.
- **P6 — chamada virtual:** entrada `{ s16 delta; s16 idx; pfn }` (ver as observações abaixo).
- **P7 — diagnóstico:** se o diff é só de registradores float (`$fN`), vá direto a P5; não gaste tempo reordenando o C.
- **P8 — índice direto no vetor de structs:** `D[i].campo` no lugar de `(D + i)->campo`, de `&D[i].campo` com ponteiro intermediário ou de `*(T *)((char *)D + i * N + off)`. Casaram assim `FUN_001aa800` (que estava a 2 palavras com `(D + i)->b4` e temporária), `FUN_001cd490` e `func_001036D8` (esta já estava no main assim: laço com `D[i].f`; com `p++` no lugar do índice dá 20 diferenças). Em `FUN_001aa6a8` e `FUN_001aa720` (índice 2D `b*0xB + a*0x78 + 0x14` em `char[]`) 17 formas ficaram em 2 palavras: o jogo soma a base em `$v0`, o cc1 em `$a1` no último `addu`. Casaram com **`q = (unsigned char *)D - (-(b * 0xB + a * 0x78)); return q[0x14];`** (achado do permuter automático na `FUN_001aa720`; vale para `FUN_001aa6a8`): a subtração de um negativo inverte a ordem dos operandos do `addu` final. Outra saída do permuter na `FUN_001aa720`: temporária `new_var = D` com um `if (new_var) {}` depois do `return`, que só dá uma referência a mais (P5).
- **P9 — temporária para o endereço parcial:** `new_var = (D + j * 8) + i * 0xB8; return *(int *)(new_var + 0x90);` (`FUN_001cd120`; achado do permuter). A soma sem a temporária dá 2 palavras.
- **P10 — temporária que antecipa uma conta ou cópia:** `new_var = &a->fc->s;` antes do `if` (`FUN_0019f790`), `new_var = arg0;` (cópia do argumento, fixa o registrador salvo) e `new_var2 = *(s32 *)(arg0 + 0x334);` lido antes da store (`FUN_00137ce8`). Sem contraste isolado.
- **P11 — tipo de retorno e ordem do teste:** `u8 f(o) { if (o->b10 & 1) return o->b10; return o->b10 & 0xF9; }` (`FUN_002b7d18`): retorno `u8`, caminho do bit ligado primeiro, sem variável de resultado.
- **Comparação rápida sem a bancada:** `Target` de `watch_diff` com `build=` numa pasta temporária.

## Observações do lote `20261208-123610-001-fase8-valor` (sem entrada)

- **Temporários de chave em níveis de pilha (`FUN_001ac028`):** a busca escrita como macro (arrays no bloco) e a leitura como função `static inline` com o próprio array dão o layout de 12 chaves do jogo e o cache dos endereços só na busca; as chaves em `{ }` em volta da chamada inline mudam o layout.
- **Bits de `float` por duas uniões em função inline (`FUN_0027c0a8`):** uma união só, no chamador, deixa um `daddu` a mais depois da conversão.
- **`sqrtf` (`FUN_00109f40`):** o callee precisar se chamar `sqrtf` e os `nop`s antes do `div.s` viraram regras do build (abaixo).

## Padrões da FUN_001a43f8 (09/12/2026, casada à mão, 146/146)

- **Cópia de 12 bytes de resultado de função (`ldl`/`ldr` + `lw`, depois `sdl`/`sdr` + `sw`):** escrever como atribuição de struct (`*(struct V12 *)dst = *(struct V12 *)fn()`), onde `struct H8 { u64 v; } __attribute__((packed)); struct V12 { struct H8 h; u32 t; };`. Isso dá alinhamento 4 e tamanho 12; o endereço de destino é calculado antes das cargas e a ordem de `move a0/a2` antes do `jal` sai igual. Carregar e gravar os pedaços à mão (u64 + u32) agenda o cálculo do destino depois e troca a ordem dos argumentos.
- **`u64` em struct packed:** `unsigned long long` dentro do struct vira cópia de 16/20 bytes, e `u32` dentro de struct packed vira `lwl`/`lwr`. Use `u64` de `common.h` (`unsigned long` no EE) e não escreva `long` (lint:long). O arquivo precisa de `#include "../include/common.h"`; o `probe_compile` só acha o include se o .c estiver em `decomp/<pasta>/`.
- **Laço de busca (contagem, índice, tipo, limite) com registradores trocados:** `register s32 x asm("$N")` na variável muda a escolha de todo o laço (`t0`=contagem, `a1`=índice, `a2`=tipo, `a3`=limite). Depois de acertar a cópia, só três pins eram necessários: `lim` em `$7`, a comparação `c = n < lim` em `$2` (senão o `slt` reaproveita `a3`) e `t` em `$6`. `n`, `i`, os argumentos da `FUN_00174bc8` e `lim = 0` antes do laço sobraram.
- **Ordem de `move` antes de `jal` e do endereço de destino:** não depende da ordem das atribuições no C nem de pinar os argumentos; vem da forma da cópia (primeiro item).
- **Permuter:** 8 min + 5 min + 6 min não acharam; as duas diferenças de ordem só cederam com a forma da cópia.

## Padrões do match manual de 10–11/12/2026 (o jogo é C++ do g++ 2.95, casado em C)

O JLH foi compilado com g++ 2.95 sem exceções; casamos com o `cc1` de C. Os itens abaixo traduzem construções de C++ para C e registram as alavancas do escalonador e do alocador. Arquivos de trabalho em `local-data/manual/<função>.c`. Ainda sem `contrast.c` isolado, por isso ficam fora do `map.tsv`.

### Objetos globais e structs

- **C1 — global que é objeto no C++ (`FUN_001a4038`, 13 → 0):** os bitsets `D_003FB088`/`D_003FB090` são instâncias de uma classe com membro `u32 v[2]`. Em C: `struct BS { u32 v[2]; }; extern struct BS D_003FB088, D_003FB090;` e `D_003FB090.v[w] |= 1 << b;`. Declarados como `extern u32 D_x[]`, ficam presos em 13 palavras: no `sched1`, a leitura do bit perde a prioridade para os `lui` dos bitsets e o endereço vai para outro registrador. Nada mudava o resultado: ordem no C, ~160 formas do bloco, helpers inline, `register asm`, tipos. A pista veio do modo C++ da bancada (`watch_diff --cpp`), testando construções C++ até uma casar. **Quando a ordem dos `lui`/`addiu` de globais não bate e nada no C muda o escalonamento, teste o global como struct com membro vetor.**
- **C2 — leitura de global depois dos stores em `this` (`FUN_0019f2c8`):** o global é membro de struct (`extern struct { u32 seed; } G;`). No 2.95, escalar global contra campo de struct é "sem alias" (`fixed_scalar_and_varying_struct_p`), e o `sched` sobe a leitura. `-fstrict-aliasing` não é a causa.
- **C3 — LCG como campo de struct (`FUN_00155c80`, `D_003F7278`/`D_003F7280`, semente em `D_003F727C`):** a escrita por ponteiro força a releitura do global e muda a prioridade do `sched`.
- **C4 — store de float que sai antes de um load de global escalar (`FUN_001a4640`):** o store não é "in struct" (referência do C++): `*&D[i].campo = v;`.

### Métodos, construtores e temporários

- **C5 — métodos e construtores inline viram `static inline` (`FUN_00163408`, 285 → 23):** no 2.95 o inline é feito no RTL. Parâmetro que recebe `&local` é substituído direto e o endereço é rematerializado (`addiu aN,sp,N` a cada uso). Quando o jogo repete `addiu aN,sp,N`, use inline; quando guarda o endereço em `sN`, use acesso direto. O inline também impede o fold de árvore (`x==15||x==16` vira faixa no C).
- **C6 — `move sN,sp` / `addiu sN,sp,K` no prólogo (`FUN_001a4640`, `FUN_002cae10`):** é um ponteiro explícito para o local (`T *p = &tmp;`), não inline. Constante carregada em `sN` logo no início (`li s4,19`) é uma variável inicializada no topo.
- **C7 — chamada virtual:** calcule o `this` ajustado (`mgr + e->d`) e a entrada da vtable antes de avaliar os argumentos. Retorno de struct por valor numa vcall (`FUN_002cae10`): `&tmp` em `a0` e o `this` em `a1`, explicitamente. Construtor derivado inline: copy-ctor da base, vptr e campos. Destrutor: vptr de novo e dtor da base com 2.
- **C8 — construtor `V3(x,y,z)` inline junta os stores no fim (`FUN_00186828`); soma de vetores com todas as cargas antes dos stores (`FUN_00155c80`):** `VSet(out, a->x+b->x, ...)`.
- **C9 — `bool` do C++:** prefira `x = 0; if (c) x = 1;` (dá `li t,1; move x,t; movz x,zero,c`). `(c) != 0` no C vira extração por shift. Bool de método (`x != 6` dentro de inline) gera `xori` + `bnezl`; escrito direto, sai `li` + `bnel`.
- **C10 — `std::min`/`std::max` por referência (`FUN_0018c218`):** `*b < *a ? b : a` sobre ponteiros, com a constante gravada na pilha. Os slots de locais com endereço tomado saem na ordem em que o endereço aparece no RTL: `imax(&lo, imin(&hi, &x))` dá hi/x/lo. Parâmetro de byte guardado sem `andi` é `s32` no protótipo.
- **C11 — `min.s`/`max.s` (`FUN_00186828`):** vêm de inline com asm (`asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b))`), não de `-ffast-math` (que quebra divisões de 21 casadas). O asm também impede o `reorg` de pôr o `max.s` em delay slot.

### Parâmetros, chamadas e variáveis

- **C12 — struct grande por valor no parâmetro (`FUN_00182890`):** `f(Vec3 a, ...)`. No EABI vai por referência e o chamado copia para a pilha no prólogo (`ldl`/`ldr`/`sdl`/`sdr`). Não escreva `a = *lo` com ponteiro.
- **C13 — posição do float no protótipo do chamado (`FUN_001f4ba0`):** muda a ordem dos `move` de argumento mesmo com os mesmos registradores (`(void*, f32, Obj*, s32)` dá `a0,f12,a2,a1`).
- **C14 — args extras antes de um `jal` (`FUN_001a4640`):** se `a2`/`a3` já têm valores vivos antes da chamada, costumam ser argumentos extras (printf de erro `FUN_00380ec0(8, msg, t, lim)`). O registrador também denuncia: na `FUN_001fc208` (+0x0450; 2), `D_003F736C` carregado em `t0` em vez de `v1` era o quinto argumento do log.
- **C15 — valor no registrador de um parâmetro morto (`FUN_001a4038`, versão sem C1):** o C++ reatribui o parâmetro (`h = T[h].bit;`); variável nova vai para `v0`/`v1`. Valor de retorno de chamada em `a1` em vez de `a0` (`FUN_00108660`): declare a variável dentro de cada ramo. Na `FUN_001a4840` (14/14, 13/12/2026): `andi a0,a0,0xff` é `h &= 0xFF;` no parâmetro, e o store vai por `static inline` que recebe `&D[h]`. Sem o inline restam 2 diferenças (ordem do `addu`); sem reatribuir, 5.
- **C16 — retorno único (`FUN_001f4ba0`):** `r = -1; if (o) r = f(o); return r;` evita `b` + epílogo duplicado.

### Laços

- **C17 — `p = &arr[i]` dentro do corpo do `for` (`FUN_00108860`):** vira giv reduzido pelo `loop.c`, com o init depois do teste de entrada. No init do `for`, sai antes do teste.
- **C18 — `arr[i]` com `i++` (`FUN_00322348`):** a redução de força cria o deslocamento depois do teste de entrada; `*(char*)arr+i` com `i += 4`, não.
- **C19 — `while (f(i)) { g(f(i)); i++; }` contra `for (; f(i); ) g(f(i++))` (`FUN_00188550`):** troca `s0`/`s1` e `bnezl`/`bnez`.
- **C20 — cópias de ponteiro em cadeia (`move a3,t0; move a2,a3; ...`) com o endereço calculado duas vezes (`FUN_001a36b8`):** é a expressão `ARR[i].campo` repetida em cada store, não inline aninhado.
- **C69 — busca em string com saída dentro do laço (`FUN_00148788`, 13/12/2026):** `move v0,a0`, `beq` para o `jr ra` de dentro do laço e `move v0,zero` depois dele = `for (; *s; s++) if (*s == c) return s; return 0;` com `u16 c` (13/13, confirmado no build). Com `break` e saída comum (`if (!*s) s = 0; return s;`) o cc1 gera `movz` (17 diferenças).

### Escalonador e alocador (quando a forma está certa e só a ordem difere)

- **C21 — ordem no `sched1` do haifa 2.95:** prioridade (caminho crítico) → peso de registrador (SET +1, cada REG_DEAD −1; só no `sched1`) → classe → nº de dependentes → luid. O `sched2` desempata pela ordem de saída do `sched1`. Diagnóstico: `ee-gcc -S -Os -G8 -dS -dR -dl`, depois ler a visualização por ciclo em `.sched`/`.sched2` e "Register dispositions" em `.lreg`. Fonte do gcc 2.95.3: `raw.githubusercontent.com/gcc-mirror/gcc/releases/gcc-2.95.3/gcc/<arquivo>`.
- **C22 — prioridade do global-alloc é inteira (`FUN_00322348`):** `floor(floor_log2(n)*n*10000/len)`. Pseudos com o mesmo nº de usos empatam e o desempate é o nº do pseudo (o menor primeiro); ±1–2 insns na região viva mudam qual valor vai para a pilha. Trocas de registrador "globais" costumam vir de um bloco distante com pseudos a mais.
- **C23 — `asm` vazio como último recurso (sempre com comentário):** `asm("")` conta como insn sem código (no bloco 0 vira barreira do `sched1`; casou a `FUN_00322348` com dois). `asm("" : "=r"(p) : "0"(p))` em cadeia atrasa 1 ciclo cada no `sched1`, mas ocupa um slot no `sched2`: casou a `FUN_00180560` com quatro, pondo o `sw` no delay slot do `jal`. Na `FUN_001a4038`, a mesma técnica só chegou a 6 dif.; a solução real era C1. Antes de recorrer ao asm, procure a construção C++ (C1).
- **C24 — `local-alloc` (`update_equiv_regs`):** troca e move cargas de pseudos usados uma vez **entre blocos** (`FUN_00180560`: `$4=r127` virou `$4=[D]`, carga movida para perto do uso, depois do `sched1`). Não age em pseudos de um bloco só.
- **C25 — offset de campo que o cc1 dobra no símbolo (`FUN_001cd088`, `FUN_001abe00`; resolvido na `FUN_001cd088`, 13/12/2026):** com base global + índice em registrador, o cc1 junta `+ 0x8C` (ou `+ 0x14`) no `%lo` do símbolo (`addiu v0,v0,140`), enquanto o jogo mantém o offset no `lw`/`sb`. Tentados sem efeito: struct de campo, `static inline` getter, ponteiro para o campo, `.extern`, soma em variável. Restam 2 e 5 palavras. **Resolução (`FUN_001cd088`, 14/14):** o campo é membro de um vetor dentro do struct e o acesso é uma expressão só, `D[a].vaga[b].obj` (struct de 0xB8 bytes com `vaga[4]` de 8 bytes em +0x8C), que mantém o `140` no `lw`. Não casa: `static inline` recebendo `&D[a].vaga[b]` (2), ponteiro local para o elemento ou para a entrada (11). Declarar `D[]` ou `D[2]` dá o mesmo. `FUN_001abe00` não foi retestada. Build byte a byte ainda não confirmou.
- **C26 — par irmão com o mesmo resto (`FUN_0039c990`/`FUN_0039d398`, 4 palavras cada):** singleton `if (*(s32*)self == 0) { init(); ctor(self, A, B); } return self;`. O `move a0,s0` vai para o delay slot do `jal` no nosso C, e no jogo fica entre o `lui a1` e o `lui a2`. Uma correção deve servir aos dois.
- **C27 — dica de flag (`FUN_001f5e48`):** o diff aponta `-Os -G8 -fno-schedule-insns` como mais próximo (10 palavras, contra 11 com `-Os -G8`) e nenhuma das 120 ordens de stores casa; pode ser função compilada com outra flag. O laço de lista de `FUN_00193538` (`for (n = n->next; n && c < 0x11; n = n->next) c++;`) fica em 5 palavras: o cc1 duplica o teste de entrada que o jogo não duplica. **Atualização (13/12/2026):** a `FUN_001f5e48` casou (12/12) com `-Os -G8`, sem outra flag: o contador `D_003F736C` declarado como struct de um campo (C30) e o store de `+0x14` (`D_003B8EE8`) escrito **antes** do byte em +0. Desfazendo só a ordem voltam 5 diferenças; só o struct, 11. A busca de ordem só achou com as duas coisas juntas: variar também a declaração do global durante a busca. Build ainda não confirmou.

### Temporários, arrays e condições (12/12/2026, `FUN_001ce5a0`, `FUN_00299808` e `FUN_00335898`)

Comprovados só na função citada; os números são diferenças no placar, e algumas rodadas juntaram mais de uma mudança.

- **C28 — inline que devolve struct por valor, resultado sem uso (`FUN_001ce5a0`, +0x6dc; 560 → 333 e 322 → 177):** `static inline V3 norm(V3 *v)` chamada como `{ V3 u = norm(&v); }`. Com a chamada solta, sem o local `u`, a cópia cai em outro slot. Sintomas: `addiu aN,sp,K` deslocados em 16 e troca global de registradores salvos (`s4`/`s5`), causada por um temporário a mais. Locais usados num trecho só vão num bloco próprio, para o slot ser reaproveitado. Na `FUN_001c0d30` (14/12/2026, sem build byte a byte) (+0x00ec): vetores de `char` declarados num bloco **depois** dos construtores inline pegam os slots seguintes aos temporários deles; no topo da função, 11.
- **C29 — array global com o tamanho real (`FUN_001ce5a0`, +0x88, +0x1a78, +0x2408, +0x24a4; 177 → 125):** `extern s32 D_x[2];` em vez de `extern s32 D_x[];` muda a ordem das cargas de endereço e de valor, mesmo fora do gp. Testar quando só a ordem de `lui`/`addiu`/`lw` de uma tabela difere. Também em laço curto de init (`FUN_00189f50` e `FUN_001cce08`, 13/12/2026): quando o jogo refaz `lui`/`addiu` do vetor **dentro** do laço (`addu v0,i,v0; sb i,0(v0)`), um `for (i = 0; i < 2; i++) D[i] = i;` com `extern s8 D[2];` casa. Com `D[]` voltam 3 diferenças (endereço fora do laço). As notas antigas de "cc1 tira o lui do laço" eram isso. Na `FUN_001c0d30` (14/12/2026, sem build byte a byte) (0x001C1B5C): vale também para um global escalar lido logo depois de stores no objeto. `extern s32 D_003F85F0[1];` com `.extern D_003F85F0, 4` mantém o `lw` depois dos `sw`; como `s32`, a carga sobe para o delay slot do desvio anterior (13).
- **C30 — `*&s->campo = x` força reler um global escalar (`FUN_001ce5a0`, +0x27e0; 93 → 62):** é o efeito do C4, agora com a releitura depois do store. Outra forma, quando a releitura falta em todos os usos: declarar o global como struct de um campo (`typedef struct { s32 n; } X; extern X D_...;`); na `FUN_00200b60` (+0x1260) voltar ao escalar custa 60. Na `FUN_001fc208` (+0x009c; 12), `*&self->angle = f(...)` faz o store sair antes da leitura do global no teste seguinte. Na `FUN_001c0d30` (14/12/2026, sem build byte a byte) (0x001C11C4): a releitura de um `int` global depois de dois `swc1` no objeto também sai do struct de um campo (com `extern s32`, 21). Também decide o lugar da carga gp de um argumento (`FUN_00279340`, 14/12/2026, sem build byte a byte): para o `lw a0,%gp_rel(D_003F7368)` ficar no delay slot do `jal`, depois do `mtc1` do argumento `float`, o global é struct de um campo; como `s32`, a carga sobe (6). O mesmo com o contador `D_003FABCC` da `FUN_002eb4c8` lido antes de um `bgtz` (como `extern s32 D[]`, 5). Na `FUN_00177648` (0x00177648; 30), quatro globais gravadas a partir de campos de uma imagem só casam como structs de um campo; com `*&` continuam 30.
- **C31 — comparação de handles numa só condição (`FUN_001ce5a0`, +0x118c; 31 → 0, junto com um ponteiro local para o handle):** `r = 0; if ((!ok(a) && ok(b)) || (ok(a) && (!ok(b) || (*a)->w != (*b)->w))) r = 1;` gera `bnezl`/`beqzl`/`bnel` com `li r,1`. Um `if/else` com dois `r = 1` vira `xor` + `movz`.
- **C32 — `c ? 0 : (x & y) != 0` (`FUN_001ce5a0`, +0x2490; 42 → 41):** gera `bnezl`; o `if/else` equivalente gera `bnez`.
- **C33 — inicializador estático gerado por script (`FUN_00299808`, 2502/2502):** com centenas de construtores em sequência, seguir as constantes do asm até cada `jal` e emitir o C. `lui` sem `ori` no asm do splat vale só a parte alta: `(0x4000800 >> 16)` é `0x4000000`.
- **C34 — ramos que dividem a mesma região da pilha (`FUN_00335898`, sp+0x60 a sp+0x3F0; 234 → 165):** no jogo, as variáveis de blocos irmãos reaproveitam os slots; no nosso C, várias ganharam slot próprio e o frame cresceu (causa não encontrada: `-fno-strict-aliasing` não muda nada). Uma `union` no nível da função, com uma struct por ramo e os espaços vazios declarados, reproduz os deslocamentos. Sintoma: frame maior e os mesmos acessos com outro `K(sp)`. Confirmado na `FUN_00211758` (união de dois vetores com a struct copiada em sp+0xC0; 108 sem ela) e na `FUN_0020ef18`. Cuidado: a base da união é calculada assim que qualquer membro é usado; na `FUN_0020ef18` (+0x0174; 7), os vetores do começo do quadro tiveram de ficar em variáveis próprias. Na `FUN_002eb4c8` (14/12/2026, sem build byte a byte), `union { char text[0x10]; V3 dir; }` põe o buffer de um ramo e o vetor do trecho seguinte no mesmo sp+0x20 (22).
- **C35 — linha de tabela local sem redução de força (`FUN_00335898`, +0x17a4 e +0x1b20; 81 → 38, junto com o C36):** o jogo refaz `sll v0,i,6` / `addu` a cada volta. Dentro da `union` do C34, `tabela[i]` direto vira ponteiro somado no laço; com `static inline u16 *row(u16 (*t)[32], s32 i) { return t[i]; }` sai como no jogo.
- **C36 — incremento dentro do argumento (`FUN_00335898`, +0x05e0 e +0x078c):** `f(D, fmt, ++n)` e `f(buf, fmt, k++)` mudam a ordem dos `lui`/`addiu`/`move` dos argumentos em relação a `n++;` numa linha separada. Testar quando só essa ordem difere antes de um `jal`. Vale também para chamadas dentro dos argumentos (`FUN_0015ec98`, +0x02b0, 14/12/2026): `f(buf, fmt, g() / 1024, h() / 1024, i() / 1024)` carrega o formato antes das três chamadas; guardando cada quociente numa local antes, voltam 39 diferenças.
- **C37 — dois finais iguais que o jogo não juntou (`FUN_00335898`, +0x1600; 38 → 15):** o cc1 junta finais de ramo idênticos (cross-jump) mesmo quando um usa a constante e o outro um registrador com o mesmo valor. Se o jogo mantém a cópia, `asm("");` comentado no fim de um dos ramos impede a junção; `return` em cada ramo não teve efeito. É o recurso de último caso do C23; a forma real do C++ é desconhecida.
- **C38 — macro ou inline na chamada virtual (`FUN_00335898`, laço em +0x0ec0; 150 → 85):** a mesma leitura do banco escrita como macro trocava os registradores salvos do laço inteiro; como `static inline` recebendo `Key *`, casou. Não é regra geral: na mesma função, passar a consulta do slot 15 para inline piorou (81 → 387). Testar as duas formas por chamada.

### Pacotes DMA/VIF/GIF e pilha (12/12/2026, `FUN_0017eb70`)

Comprovados só nessa função (0 diferenças no placar, 1622/1622; build byte a byte ainda não rodado). Cada número é o que volta de diferenças ao desfazer **só** aquele item no C final. Os inlines de pacote partiram dos da `FUN_00180560`.

- **C39 — cursor que avança no mesmo registrador (+0x0614; 16):** `addiu v0,v0,4; move v1,v0; sw v0,0(sp)` é `*(*(u32 **)&k->p)++ = x;`. Com `u32 *q = (u32 *)k->p; *q = x; k->p = (u8 *)(q + 1);` sai outro registrador. `*((u32 *)k->p)++` dá os mesmos bytes, mas o clang do portão de portabilidade recusa (lvalue cast). O mesmo com `float`: `*(*(f32 **)&k->p)++ = x;` (`FUN_00190418`, 0x00190418, cópia de `Mat4` para o pacote; `addiu v0,v0,4` no registrador do cursor logo depois do primeiro `swc1`). Com `f32 *q` local, todo o bloco seguinte sai com outra base: 232 diferenças a mais (de 32 para 264 no placar; build byte a byte ainda não confirmou).
- **C40 — tag montada em comandos separados (+0x0af0; 117):** `v = (u64)a << 32; v |= 0x30000000; v |= n;` mantém `li a0,3` e `lui a1,0x3000` em dois `or`. Numa expressão só, com `n` constante, as duas constantes viram uma.
- **C41 — laço de alinhamento com a constante literal (+0x0090; 55):** `li v1,12` refeito dentro do laço = um inline por resto (`!= 0xC`, `!= 0`). Com o resto como parâmetro do inline, a constante fica em um registrador só.
- **C42 — cor desmontada na própria chamada (+0x105c; 97):** `srl` guardado em `sN` e `andi 0xff` refeito a cada uso = inline com parâmetros `u8` recebendo `c, c >> 8, c >> 16`. Com os componentes em locais, o `andi` é feito uma vez e o resultado fica guardado.
- **C43 — `v = (X, Y, h)` antes de calcular o que se subtrai (+0x0ff0, +0x11a8; 12):** gravar o vetor, calcular o deslocamento e só então `v -= off` acerta `f4`/`f5`. Subtrair direto na construção troca os dois. Testar quando dois `mul.s` independentes saem com os registradores trocados.
- **C44 — slot de spill segue o nº do pseudo (+0x0c60, +0x0d58; 12):** quando só trocam os `K(sp)` de duas variáveis derramadas, declarar cada uma no bloco em que nasce (`{ s32 ok = 1; ... }` aberto depois de `prim`). Inverter a ordem das declarações no mesmo bloco não teve efeito.
- **C45 — ponteiro em dois comandos (+0x0a58; 17):** `base = o + n * 16;` e `base += 16;` antes do laço, em vez de uma expressão só, acerta a alocação do laço inteiro. O índice antes da base (`st * 8 + base`) vale mais 1 (+0x0ab4).
- **C46 — bit de máscara `s64` (+0x0a80; 15):** `li v0,1; dsllv; and` = máscara vinda de inline (`static inline s64 bit(s32 n) { return (s64)1 << n; }`). `mask & ((s64)1 << n)` escrito direto vira `dsrav` + `andi 1`.
- **C47 — `movz` que sai um ciclo depois (+0x0ae4; 2; recurso de último caso do C23):** `asm("" : "=r"(y) : "0"(y));` no valor alternativo, antes de `if (!c) z = y;`, deixa o `li` independente passar à frente do `movz`. A forma real do C++ não foi achada, apesar de cerca de 60 variantes.

**`FUN_00200b60` (1893/1893), a irmã `FUN_0024f8d0` (1881/1881) e 24 inicializadores estáticos, 12/12/2026.** Números = diferenças que voltam ao desfazer só aquele item no C final, medidos no watch_diff. Salvas na bancada; o build byte a byte ainda não confirmou.

- **C48 — o mesmo endereço é recalculado (`addiu s1,s5,0x34` duas vezes) em vez de reaproveitado (`FUN_00200b60`, +0x0b2c e +0x1130; 7):** com `-Os` o g++ 2.95 usa o gcse clássico, que desiste quando duas ocorrências do cálculo alcançam o ponto. Casa: passar `&self->campo` a cada uso por um método inline (`static inline void *h_get(void **h)`). Não casa: guardar em `h = &self->campo` e usar `h` em tudo. O mecanismo foi deduzido do comportamento e dos dumps, não lido no fonte do compilador. Na `FUN_001c0d30` (14/12/2026, sem build byte a byte) (0x001C1504 e 0x001C1598): o inverso parcial. O original guarda `this+0x5F8` na pilha (`lw a0,0x80(sp)`) na segunda chamada e refaz `addiu a0,s3,0x5F8` na terceira. Casa: variável `q = (char *)self + 0x5F8;` só na primeira chamada e a expressão `(char *)self + 0x5F8` escrita nas outras duas; com `q` na segunda, a terceira passa a ler da pilha (1).
- **C49 — só `f0`/`f1` trocados num par x/y (`FUN_00200b60`, +0x09a8; 4):** declarar `x` e `y` antes do `if` e usá-los nos dois ramos. Variável usada em mais de um bloco vai para o alocador global e muda quem pega `f0`. Cerca de 50 formas dentro do próprio bloco não mexeram na troca.
- **C50 — `li` na variável errada em `len = 1; t = 1;` (`FUN_00200b60`, +0x0b34; 2):** com as duas atribuições vizinhas, o cse carrega a constante na variável que vive mais e copia para a outra. Um comando entre elas (`len = 1.0f; h = &self->tgt; t = 1.0f;`) impede a troca.
- **C51 — endereços `sp+K` guardados em `sN` ou derramados, quando o original refaz `addiu aN,sp,K` a cada uso:** montar o objeto por construtor inline que recebe os ponteiros. `box_init(&caixa, &c, &h, ...)` (+0x0818; 97 se uma das caixas for montada campo a campo) e `xf_set(xf, p, &ray, &t1, &t2)` (+0x13b8; 186). O total de diferenças engana nesse caso, porque um spill desloca o quadro inteiro: comparar também com registradores e deslocamentos neutralizados. Vale também para o "construtor" que só zera: `static inline void mat_clear(Mat4 *m) { FUN_00374bec(m, 0, 0x40); }` mantém `addiu a0,sp,K` direto no `memset`; chamando o `memset` no corpo, o endereço vai para um `sN` (`FUN_00190418`; 42 diferenças a mais com a 4x4 e 178 com a 3x4).
- **C52 — o inverso: `sp+K` fica em `sN` só num trecho (`FUN_00200b60`, +0x0edc; 45):** `d = &t;` dentro do bloco que usa. No topo da função a diferença é 94.
- **C53 — `neg.s` com constante (`FUN_002f9ad8`; 125):** `f32 k = 120.0f;` e `-k`. O literal `-120.0f` gera outro `lui`/`mtc1`. O mesmo na `FUN_002e22a0`.
- **C54 — zero relido da memória, `sw zero,8(v0)` e depois `lwc1 f20,8(v0)` (`FUN_002df690`, +0x0064; 66):** atribuir os campos direto (`D.z = 0.0f;`), depois das outras globais. Por um `v3_set` inline sai `mtc1 zero,f20`.
- **C55 — vetor estático com construtor ou destrutor:** `T *p = arr; int i; for (i = n - 1; i != -1; i--) { ctor(p); p++; }` e `if (arr) { T *p = arr + n; while (p != arr) { p--; dtor(p, 0); } }`. Vetor 2D: construtor de linha inline, e destrutor como vetor de uma dimensão. Aparece em 13 dos 24 inicializadores; 11 casaram de primeira. Stores fora de ordem entre os construtores: buscar por script a ordem dos comandos (resolveu `FUN_00181530`, `FUN_001bdf10` e `FUN_002790b0`).

**Sete pares de irmãs, 13/12/2026:** `FUN_0020ef18`/`FUN_00247e28`, `FUN_00200198`/`FUN_0024ef18`, `FUN_00211758`/`FUN_00213088`, `FUN_001fc208`/`FUN_0024afc0`, `FUN_001fdc48`/`FUN_0024ca18`, `FUN_002038c0`/`FUN_002520f0` e `FUN_002c2718`/`FUN_002c3878`. Todas com 0 diferenças e salvas na bancada; o build byte a byte ainda não confirmou. Os números são as diferenças que voltam ao desfazer só aquele item no C final.

- **C56 — `%hi` de uma tabela refeito num bloco distante, quando o nosso C o guarda em `sN` desde o prólogo (`FUN_001fc208`, +0x04c8; 42):** o inline que calcula o índice precisa de dois `return` (`if (G.n >= 1 && G.n <= 5) return G.n; return l;`). Com `c ? G.n : l` ou `v = l; if (c) v = G.n;` o `movn` final é o mesmo, mas o `%hi` é reaproveitado. Hipótese, coerente com o C48: os desvios do inline ainda separam os blocos na hora do gcse, e duas ocorrências alcançam o ponto.
- **C57 — chamada direta ou por inline decide se `&local` e constantes ficam em `sN`:** quando o original guarda `sp+K` ou o `1.0f` entre chamadas, a chamada tem de estar direta no corpo (ou em macro): `FUN_0020ef18` (+0x0114 e as outras sete consultas de osso; 287) e `FUN_00211758` (+0x0184; 31). Quando o original refaz `addiu aN,sp,K`, é o contrário: `static inline void list_free(List *l)` na `FUN_001fc208` (+0x061c; 39). Completa C5, C38 e C51; testar as duas formas por chamada.
- **C58 — `lw v0,4(s1)` / `sw a0,4(s1)` num laço, e o nosso C cria um ponteiro para o campo (`FUN_002038c0`, +0x0198; 15):** o inline recebe o objeto (`irand(self)`) e não `&self->seed`. O mesmo na `FUN_001fdc48`.
- **C59 — cada laço com o seu contador:** quando só os registradores de dois laços seguidos trocam, declarar um contador (e um limite) por laço em vez de reaproveitar `i`/`k`. `FUN_00200198` (+0x05c4; 16 no inteiro, e +0x07e8; 10 nos floats) e `FUN_0020ef18` (+0x1354; 8). Também entre laços `for` que reaproveitam `i` (`FUN_0015ec98`, +0x005c a +0x060c, 14/12/2026): o terceiro laço com contador próprio; com um só, todos vão para o mesmo registrador salvo (18). Na `FUN_00190418`, separar o contador do laço de 16 do laço de 32 vale 8 (14/12/2026).
- **C60 — último elemento de um vetor, `addiu v0,v0,-1` antes da multiplicação (`FUN_00211758`, +0x04ac; 9):** `i = n - 1; x = arr[i];`. Com `arr[n - 1]` o cc1 põe o `-1` no deslocamento da carga (`ldl a0,-17(v0)`).
- **C61 — ordem das cargas numa fração ou comparação com global (`FUN_0020ef18`):** o divisor calculado antes, numa variável (`s32 len = b - a; f = (f32)(t - a) / (f32)len;`), acerta os registradores de +0x0efc (7). Em `if (self->t1 <= G)` o campo é lido antes do global; `G >= self->t1` inverte (+0x1538; 10).

**`FUN_00141bf0` (130/130), 13/12/2026:** rotação de duas linhas de uma `Mat33` no lugar, com um `switch` por eixo. Medido com `-Os -G8` no watch_diff; o build byte a byte ainda não confirmou.

- **C62 — um só temporário para todas as rotações da função:** `f32 t;` no topo e, em cada componente dos três `case`, `t = a*p + b*q; q = (-b)*p + a*q; p = t;`, com `p`/`q` escritos como `m->m[i][j]`. Um `t` por `case` deixa 6 diferenças; um `t` por componente, 136; calcular `q` no temporário e gravar `p` primeiro, 122. Sintomas no original: os três resultados novos de `p` saem no mesmo registrador (`add.s f11` seguido de `swc1 f11`, três vezes), `b` vai para `f12` e as cargas vêm aos pares (`p0`, `q0`, `p1`, `q1`...). Buscar a ordem dos comandos com temporários separados parou em 75 diferenças. Testar o temporário compartilhado antes de qualquer busca de ordem.

**`FUN_00150380` (185/185, 13/12/2026, salva em `manual/20261213`):** construtor com 16 parâmetros (8 floats em registrador, 4 na pilha), sub-objeto em +88 com duas cores de 4 `s16` e vetor em +136. Foi de 90 a 2 diferenças à mão; as 2 últimas caíram com C68. Histórico: `local-data/manual/FUN_00150380.notas.md`.

- **C63 — desempate do `sched2` entre stores de mesma prioridade:** quando as stores têm a mesma prioridade e o mesmo nº de dependentes, as que fazem o primeiro uso de um registrador-fonte (no RTL, o `insn_list` para a definição vem no fim do LOG_LINKS) saem num grupo depois das outras. Dentro de cada grupo, sai primeiro a que vem antes no fonte. Com isso dá para deduzir a ordem do fonte a partir do asm: a store de `h10` (primeiro uso de `hB`) sai depois da de `h18`. Correção (dumps com `-fsched-verbose-6`): o `sched2` desempata pela ordem de saída do `sched1`, e no `sched1` a ordem é peso de registrador (a store que é o último uso da variável sai antes), depois nº de dependentes, depois ordem no fonte. A hipótese de "uso anterior de `hA`" estava errada: veja C68. Na `FUN_0015ec98` (+0x05bc, 14/12/2026), `D_003F786C = 1; D_003F7E90 = 1; D_003FAC4C = 0;` sai como `sw zero` (`AC4C`), `sb` (`7E90`), `sw` (`786C`) com um só `li`; escrito na ordem do asm voltam 34 diferenças. Na `FUN_001c0d30` (14/12/2026, sem build byte a byte): a regra previu a ordem do fonte em três grupos de stores de constantes. No asm, as que usam a constante pela última vez saem primeiro; o fonte é a ordem natural. Escrever na ordem do asm custa 8 (halves de 0x001C0E6C), 8 (+0x398, 0x001C1B4C) e 3 (+0x788, 0x001C15E8).
- **C64 — `li a0,1; slt; movn a0,v1,v0` = `n = m > 0 ? m : 1;`** (29 → 25). `if (!(n > 0)) n = 1;` gera `movz` (29); `n = 1; if (m > 0) n = m;` dá 27.
- **C65 — valor calculado antes do desvio e sobrescrito no `else`:** quando o `div.s` sai antes do `bc1f` e o ramo falso só carrega outra constante no mesmo registrador, calcular o valor antes do `if` (`scale = 1.0f / (f32)n; if (0.0f < t) {...} else { scale = 1e-5f; ...}`).
- **C66 — `or` de flags `s64` sem `dsll32`/`dsra32`:** `FUN_00188fd0(o, FUN_00188fc8(o) | 0x200200)` com o parâmetro de `FUN_00188fd0` declarado `s64`. Com `s32` e um cast, o cc1 estende o sinal.
- **C67 — erros de layout parecem erros de ordem:** um `s32 pad` sobrando na struct deslocava os floats do sub-objeto em 4 bytes (`swc1 ...,48` contra `44`), e o diff mostrava isso como ordem de stores trocada. Conferir os deslocamentos das stores antes de buscar ordem (71 depois da correção).
- **C68 — tipo de retorno de uma chamada posterior decide a ordem de duas stores (`FUN_00150380`, 2 → 0):** com as stores no lugar certo, `sh a1,16` ainda saía tarde. Nenhuma ordem de comandos resolvia (cerca de 15 mil compilações de busca). O permuter achou em 7 minutos: declarar `FUN_0025a200` como `void` e não `s32`. A chamada vem depois das stores, mas o `v0` que ela define muda as dependências e o nº de dependentes no `sched`. É o mesmo efeito da `FUN_00259790` (memset): **quando só sobram 1–3 diferenças de ordem, testar `void`/não-`void` em cada chamada próxima antes de buscar ordem.** Na `FUN_0015ec98` (+0x01a0, 14/12/2026), o `sprintf` (`FUN_00375cc8`) declarado `void` em vez de `s32` troca `move a1,s0` e `move a2,v0` em volta do `jal` (2).
- **Busca por script:** subida de encosta e recozimento trocando ou movendo comandos de um bloco, com a regra de que nada é usado antes de ser definido. Levaram de 71 a 2 (cerca de 0,1 s por compilação). Processos em paralelo precisam cada um da sua pasta de build (`watch_diff.Target(..., build=...)` com o pid); com pasta compartilhada, o placar sai errado.

**Lote de 10 funções pequenas, 14/12/2026.** Medido com `-Os -G8` no watch_diff; o build byte a byte ainda não confirmou. Os números são as diferenças que voltam ao desfazer só aquele item no C final.

- **C72 — local com endereço tomado troca `s0`/`s1` com um parâmetro (`FUN_0019c980`; 11):** o original põe o parâmetro em `s0` e a constante (`0x7FFFFFFF`) em `s1`; com `s32 index;` sai ao contrário. `s32 index[1];` (ou struct de um campo) casa. O mecanismo não foi lido nos dumps.
- **C73 — endereço de string carregado em `sN` antes de duas chamadas virtuais (`FUN_0019e020`; 11):** o original faz `lui`/`addiu s0` antes das vcalls que calculam o argumento seguinte. `fmt = D_x;` numa variável antes das chamadas casa (também um inline que receba o formato como primeiro parâmetro). Na `FUN_001c0d30` (14/12/2026, sem build byte a byte) (0x001C1118): o mesmo com um `printf` de três `float` convertidos por `FUN_00345a88`: `char *fmt = D_x;` antes das conversões; com o formato direto na chamada, 338.
- **C74 — campo lido antes de um `if` que não o usa, e tabela percorrida por ponteiro (`FUN_0017d680`):** `lb` de outro campo no delay slot do desvio = `f = res->frames;` antes do `if` e `n = f + 1;` depois (sem isso, 15). `addiu v1,base,off` antes do teste de entrada do laço e `addiu v1,v1,4` no delay slot = ponteiro explícito `p = res->table; ... *p += x; p++;` (com `res->table[i]`, 9).
- **C75 — laço que sai pelo teste no topo, com `b` no fim (`FUN_0032af18`; 65):** `while (1) { x = ...; if (x > 0) { ... } else break; }`. Com `if (x <= 0) break;` o laço sai diferente. Na mesma função, a ordem `p = s->pos; c = s->data[p]; result |= ...; s->cache = c; need = rest; s->pos = p + 1; s->left = 8;` acerta os `sd` (busca por todas as ordens válidas).

- **C76 — laço de destruição de lista lê `node->next` pelo registrador errado (`FUN_00328230`; 1):** `lw s0,4(s1)` no original contra `lw s0,4(s0)` no nosso C; o `loop.c` troca `node` por `next`, que ali valem o mesmo (visto nos dumps). `if (next->obj != 0) node = next; else node = next;` antes do `do` casa (achado pelo permuter; com `if (node->obj)`, que ele propôs, `node` seria lido sem valor). Na irmã de forma `FUN_003317c8` não foi preciso: `next = next->next;` com `node = next;` no topo do corpo, `if (self->head == 0) return; next = self->head; do {...} while (next != 0);`.

- **C77 — `sq s0` e `sq s1` trocados no prólogo (`FUN_0015ce70`, `FUN_0015d840`; 2 cada):** ponteiro para um subobjeto de um retorno (`addiu s1,v0,0x10` no delay slot do `bnez`): escrever `list = &g->list;` **depois** do `if (g == 0) return ...;`. Com a atribuição antes do teste o código é o mesmo, só a ordem dos `sq` muda.
- **C78 — `mfc1 v1,f0; move v0,v1` antes de sair (`FUN_00326620`; 2):** a função devolve um float em `v0`: `union { f32 v; int i; } r; r.v = ...; return r.i;`. Struct de um float devolvida por valor não gera o par. Quando o float é testado antes de sair (`FUN_003265b8`; 10): guarde o resultado num `f32`, teste o `f32` e só converta pela union no retorno (`f32 v = f(); if (v < 0.0f) return erro; return ftoc(v);`); com a chamada gravando direto em `r.v` e o teste em `r.v`, não sai o `mov.s`/`mfc1` do original.
- **C79 — argumento condicional numa variável antes da chamada (`FUN_0015ec98`, +0x061c a +0x0654, 14/12/2026; 6):** o original põe `addiu a0,s0,%lo(x)` no delay slot do `blez` anterior e depois `lui a2` / `lb` / `li a1` / `addiu a2` / `li a3` / `jal` / `movz a2,zero,v0`. Casa: `s8 *q = D[0] != 0 ? D : 0; f(x, 1, q, 0x800);`. Não casa: o `?:` direto no argumento ou `q = 0; if (D[0]) q = D;` (o `addiu a0` sobe para antes do desvio anterior). Mecanismo não lido nos dumps. 449/449 no `watch_diff`, ainda sem confirmação do build byte a byte.
- **C80 — `tolower` sobre `char` com `movz` e um só `sll`/`sra` (`FUN_0038c998`, 14/12/2026):** `lbu a0` no delay slot do laço, `sll`/`sra` 24 no mesmo registrador, `addiu v1,a0,0x20; movz v1,a0,v0`. Casa: `static inline s32 low(s32 c) { return (T[c] & 1) ? c + 0x20 : c; }` chamada como `c = low(*p++);`, com `s8 c`. Não casa: o ternário escrito direto no laço (`c = *p++;` e depois o `?:`, 13 diferenças). Separar em `c = *p++; c = low(c);` deixa 3. A tabela é `D_003F5A81` (o `ctype` da libc, índice `c + 1`; hipótese). 32/32 no `watch_diff`, ainda sem confirmação do build byte a byte.
- **C81 — `addu` com o deslocamento antes da base na relocação de ponteiros (`FUN_001065b8`; 6):** o original faz `addu v0,v0,a1` (campo + base). `(u8 *)img + off` sai `addu v0,a1,v0`; somar em inteiro e converter o total casa: `p = (u8 *)(__SIZE_TYPE__)((u32)(__SIZE_TYPE__)p + (u32)(__SIZE_TYPE__)img);` (passa no portão). `&base[off]` e `&off[base]` não mudam nada. 36/36 no `watch_diff`, ainda sem confirmação do build byte a byte.
- **C82 — ponteiro relido da pilha entre duas gravações no objeto (`FUN_001aa188`; 7):** `sw v0,0x10(sp); sw s1,0(v0); lw v0,0x10(sp); sw v1,4(v0)`, com o endereço do ponteiro passado adiante. Com o local `T *node` e campos `s32`, o cc1 não relê. Casa: guardar o ponteiro num struct local (`struct { T *p; } node;` e `node.p->id = id; node.p->refs = 1;`). Também zera com `T *node[1];` ou com o primeiro campo `char id[4]`. A causa provável é o alias estrito (hipótese, dumps não lidos). 38/38 no `watch_diff`, ainda sem confirmação do build byte a byte.
- **C84 — `addu` com o valor de retorno somado antes do `+ 1` (`FUN_00386338`, 14/12/2026; 8):** o original faz `lw v1,0(s1); addu v1,v1,v0; addiu v1,v1,1` depois do `jal strlen`. Casa: `self->p = self->p + strlen(s) + 1;`. Com `self->p += strlen(s) + 1;` o `len + 1` é calculado primeiro, em outro registrador. 26/26 no `watch_diff`, ainda sem confirmação do build byte a byte.
- **C85 — matriz temporária única para blocos irmãos (`FUN_00190418`, 0x00190418, 14/12/2026; 95):** três trechos montam uma `Mat4` e a copiam para o pacote, todos em `sp+0x50`. Uma `Mat4 m;` por bloco faz o nosso compilador dar outro slot a um deles (quadro 64 bytes maior); declarar `m` uma vez no topo, logo depois do pacote, casa o quadro. O placar vai de 32 para 127 ao desfazer. Caso simples do C34, sem `union`. Build byte a byte ainda não confirmou a função.

**`FUN_001c0d30` (996/996 no `watch_diff`, `-Os -G8`, 14/12/2026; o build byte a byte ainda não confirmou):** construtor do herói jogável. Os números são as diferenças que voltam ao desfazer só aquele item no C final.

- **C86 — objeto embutido com vtable, `this` guardado em `sN` (0x001C12E8 a 0x001C15D0; 41):** `addiu s2,s3,0x268` uma vez e `addu a0,s2,delta` em cada chamada, mas a vtable lida por `lw v0,0x268(s3)`. Casa: `M268 *m = (M268 *)&self->vt268;` como base do `this` (`(char *)m + e->delta`) e a entrada tirada de `&self->vt268[n]`. Com `&self->vt268` nos dois lugares, o endereço é recalculado a cada chamada.
- **C87 — `addiu s4,s4,1` no delay slot do `bnez` que sai do laço de busca (0x001C1C4C; 26):** o bloco achado fica fora de linha e o contador é incrementado no delay slot. Casa: `char *name = tab[i]; if (cmp(name)) { ...; break; } i++;`. Com `tab[i++]` o laço sai com outra forma (993 instruções).

**`FUN_00279340` (179/179) e `FUN_002eb4c8` (239/239), 14/12/2026.** Medidos no `watch_diff` com `-Os -G8`; o build byte a byte ainda não confirmou. Os números são as diferenças que voltam ao desfazer só aquele item no C final.

- **C92 — constantes gravadas e relidas da memória, com um `lw` sem uso antes (`FUN_00279340`; 21):** o original faz `lw v0,0x94(s2)` (valor nunca usado), `li v0,255`, dois `sw` e depois `lwc1`/`cvt.s.w` dos mesmos campos, sem dobrar a conta. Casa: `if (self->f94) { self->fC0 = self->fBC = 0xFF; } else { self->fC0 = self->fBC = 0xFF; }` (braços iguais). Com a atribuição solta, o cc1 calcula `255 * 0.75f` na compilação. Hipótese: o rótulo depois do `if` impede o `cse`, e o `jump2` funde os braços deixando a carga.
- **C93 — soma de vetor com `x` e `z`/`y` lidos por bases diferentes (`FUN_00279340`; 16):** `lwc1 0x38(s2)` para `x` e `lwc1 4(v0)`/`8(v0)` para `y` e `z`, com `v0 = s2+0x38`. Casa: `V3 *p = &self->pos; v3_init(&tmp, self->pos.x + off.x, p->y + off.y, p->z + off.z);` (na `FUN_002eb4c8`, o mesmo dentro de um inline `v3_add(r, a, b)` com `V3 *p = a;`).
- **C94 — ordem das constantes `float` em `$f21`/`$f22` (`FUN_00279340`; 16):** quando um fator constante multiplica o resultado de um inline, escrevê-lo dentro do inline (`return v * 400.0f * fator;`) e passar só o valor. Com `v * 400.0f` no argumento, a ordem em que as constantes são carregadas nos registradores salvos muda.
- **C95 — `move sN,v0` do resultado de um inline sai no delay slot de um desvio bem depois do `jal` (`FUN_002561a0`, 14/12/2026; 11):** o original carrega o endereço seguinte em `v1` e o global em `a0` (porque `v0` ainda está vivo) e só então faz `move s2,v0`; o nosso C faz o `move` logo depois do `jalr`. Casa: a variável que recebe o resultado é reaproveitada mais adiante para outra coisa (`model = file;` antes do segundo `if`, onde o original tem `move s2,sp`). Com uma variável nova ali, voltam as 11. Achado pelo permuter depois de ~40 formas à mão. Hipótese: com duas atribuições a variável não é unida ao retorno da chamada. 212/212 no `watch_diff`, ainda sem confirmação do build byte a byte.
- **C88 — tabela de `switch` sem subtração do menor caso (`FUN_00334b58`, 0x00334B58; 62):** o original testa `sltiu v0,v1,160` direto no valor lido. Sem um caso 0, o nosso C gera `addiu v1,v0,-4` + `sltiu v0,v1,156`. Casa: acrescentar `case 0x00: break;`, mesmo que o destino seja o mesmo do `default`. Confirmado no `watch_diff` (304/304), ainda sem build byte a byte.
- **C89 — argumento repassado sai do registrador do parâmetro, não do resultado (`FUN_00334b58`, caso `SetTarget`; 5):** o original faz `move s0,s2` no delay slot do primeiro desvio e depois `move a0,s2; jal; ... movn s0,v0,v0`. Casa: inline com retorno em cada caminho (`if (cond) { T *t = f(clip, nome); return t ? t : clip; } return clip;`). Não casa: variável `r = clip; if (cond) { t = f(clip, nome); if (t) r = t; } return r;` (o argumento passa a sair de `s0`). 304/304 no `watch_diff`, sem build byte a byte.
- **C90 — a ordem dos ramos do `if`/`else` decide `bnel` x `beqzl` (`FUN_00334b58`; 3 e 10):** `bnel s1,zero,L` com a carga no delay slot e `move s1,s3` logo abaixo = `if (x == 0) x = inicio; else x = x->prox;` (com `x != 0` primeiro, 3). Do mesmo modo, o bloco que o original põe primeiro no teste duplo `url == 0 || *url == 0` é o do `then`; invertido como `url != 0 && *url != 0`, 10 diferenças.
- **C91 — endereço de string em `sN` antes das chamadas que o antecedem (`FUN_00117e68`, 0x00117E68; 5):** `lui s0` / `addiu s0` nos delay slots de `jal` anteriores e `move a1,s0` no fim = o trecho é um inline que recebe a mensagem (`static inline void meminfo(const char *msg) { u32 livre = f() >> 10; printf(2, msg, livre, g() >> 10); }`). Escrito no corpo, o endereço é calculado depois. 266/266 no `watch_diff`, sem build byte a byte.

**Lote de 20 funções, 14/12/2026 (segunda leva).** Medido com `-Os -G8` no watch_diff; o build byte a byte ainda não confirmou. Os números são as diferenças que voltam ao desfazer só aquele item no C final.

- **C96 — campo `u32` recebendo `-1` (`FUN_0015e120`, 0x0015E120; 4):** `lui v1,0xffff` + `ori v1,v1,0xffff` antes de um `sw` = o campo é `u32` (`self->x = 0xFFFFFFFFu;`). Com o campo `s32` sai `li v1,-1`, e a ordem das stores ao redor muda.
- **C97 — chave local montada por inline (`FUN_001aa0a0`, 0x001AA0A0; 31):** o original refaz `addiu a0,sp,16` / `addiu a1,sp,16` em cada chamada em vez de guardar o endereço em `sN`. Casa: `static inline void key_init(Key *k, s32 id) { base_ctor(k); k->vtbl = D; k->id = id; }` chamada com `&key`. Escrito direto no corpo não casa.
- **C98 — cursor alinhado com sinal e percurso de texto de 16 bits (`FUN_001ae990`, 0x001AE990; 11 e 9):** `while (*w != 0) w++; w++; s = (s8 *)w;` gera `addiu s0,a0,2` no delay slot do `beqz`; com `s = (s8 *)(w + 1);` são 11. No alinhamento `(p + 1) & -2` o inteiro é com sinal: `__PTRDIFF_TYPE__` casa e passa no portão; `__SIZE_TYPE__` dá 9 (o carregamento da máscara muda). `(s32)` casa mas truncaria o ponteiro num port de 64 bits.
- **C99 — busca em lista que lembra o anterior (`FUN_0032f160`, 0x0032F160; 8):** `bnel` com `move a0,v1` anulável e `lw v1,72(a0)` logo abaixo: `for (n = prev = list->head; n != 0; prev = n, n = n->next) if (n->key == k) { found = n; break; }`. Cabeça testada à parte + `while (prev->next)` não casa.
- **C100 — chamada repetida nos dois ramos (`FUN_00385488`, 0x00385488; 14):** dois `jal` iguais, um em cada braço, com o final comum depois: a chamada está dentro do `if` e do `else` na fonte. Uma única chamada depois do `if/else` dá um `beqz` em lugar de `beqzl` e outra ordem de cargas.
- **C101 — um `double` comum e uma só conversão (`FUN_00326678`, 0x00326678; 9 e 3):** dois ramos que terminam em `b` para o mesmo `jal` de `double`→`float`: cada ramo grava num `f64 r` e a conversão vem depois do `if`. O `mov.s $f20,$f0; mfc1 v1,$f20` seguinte = reatribuir a variável `float` que já estava em `$f20` (`value = conv(r); u.f = value;`; sem isso, 3).
- **C102 — expressão direto no argumento do inline e endereço de string em variável (`FUN_001ab070`, 0x001AB070; 22 e 50):** o original carrega o segundo argumento no delay slot do teste do singleton que o inline faz: passar `TAB[i]` direto na chamada, sem local antes (com locais, 22). Uma string usada numa chamada e de novo num laço, com o endereço vivo em `sN`: `const char *sep = D_x;` usada nos dois lugares (sem a variável, 50).

- **C103 — temporários construídos em cada chamada e endereço de string carregado cedo (`FUN_001ac9b0`, 0x001AC9B0; 39 e 30):** o original refaz `addiu aN,sp,K` para cada objeto de chave e mantém o endereço da string vazia em `s4` desde o início. Casa: `static inline void str_init(Str *s, const char *k)` chamado com `&a`, e `const char *empty = D_x;` declarado no topo. Chamar o construtor direto dá 39; passar `D_x` direto, 30.
- **C104 — array aberto contra array com tamanho (`FUN_00175df0`, 0x00175DF0; 4):** ordem trocada entre `lui`/`addiu` do endereço e o `lw` de outro argumento: declarar `extern char D[4];` em vez de `D[]`.
- **C105 — limite do laço lido por inline (`FUN_0015e4f0`, 0x0015E4F0; 26):** o original guarda `&self->cats` em `sN` e relê o total por ele: `i < list_size(&self->cats)`. Com `self->cats.count` no `for`, não.
- **C106 — constante dentro do construtor inline (`FUN_0015cc78`, 0x0015CC78; 30):** como parâmetro (`entry_new(5)`), o `li` sobe para um registrador salvo; escrita dentro do corpo, o `li` fica junto do `sw`.
- **C107 — um `return` em cada braço (`FUN_00323920`, 0x00323920, `amx_GetTag`):** dois testes iguais com o mesmo `li v0,0x14` = macro com `if/else`, cada braço com seu `if (...) return`. Um só `if` com o ternário dentro dá 59.
- **C108 — zerar a saída dentro do inline, antes do cálculo (`FUN_0015d648`, 0x0015D648; 4):** `*value = 0;` como primeira linha da busca inline (antes do hash por chamada virtual), não no chamador.
- **C109 — escolha depois da chamada (`FUN_001aba20`, 0x001ABA20; 47):** `attr = f() == 0 ? 5 : 3;`. Com `attr = 3; if (f() == 0) attr = 5;` a constante ocupa registrador salvo antes da chamada.
- **C110 — subtração repetida direto no argumento (`FUN_0017d000`, 0x0017D000; 4):** `jal` com `addiu a1` no delay slot trocado com o `lui`: não guardar `total - usado` em variável; escrever a expressão nos dois argumentos da chamada. Achado pelo permuter em 12 s.
- **C111 — elemento de array por conta de endereço (`FUN_001a3598`, 0x001A3598; 3):** operandos do `addu` trocados no teste do laço: `static inline` que devolve `(Key *)(i * sizeof(Key) + (__SIZE_TYPE__)self->keys)` em vez de `&self->keys[i]`. Passa no portão.

As entradas C103–C111 saem de funções com 0 diferenças no `watch_diff`, ainda sem confirmação do build byte a byte.

- **C112 — `nop` de alinhamento num ponto de junção (`FUN_001a96e0`, 0x001A96E0; 7 e 8):** o original tem um `nop` a mais antes de um rótulo que não é cabeça de laço. Casa: `do { x = f(); } while (0);` na última chamada antes do epílogo (sem ele, 7). Onde o `do/while(0)` não alcança, `asm(".p2align 3")` sob `#ifdef __mips__` passa no portão (sem ele, 8). Na irmã `FUN_001a9a28`, o `do/while(0)` em volta da atribuição de `vtbl` vale 2.
- **C113 — argumento vivo passado a uma variádica e getters inline nos argumentos (`FUN_001a75b0`, 0x001A75B0; 20 e 46):** a alocação dos registradores salvos só casa se a primeira chamada recebe o segundo argumento que já está vivo (`f(fmt, total)` com protótipo `f(char *, ...)`). A ordem das cargas do `printf` vem de getters `static inline s32 poolSize(Pool *p)` em vez do campo direto.
- **C114 — menos parâmetros do que parece (`FUN_00385618`, 0x00385618; 3):** delay slot do `jal` com outra instrução: a chamada recebe só o primeiro argumento, ainda que o segundo registrador esteja carregado.
- **C115 — `switch` com casos vazios explícitos (`FUN_0015d448`, 0x0015D448; 36):** o original tem `sltiu v0,v1,6` e tabela de saltos com entradas que vão para o `default`: escrever `case 4: case 5: default:`. Sem os `case` vazios sai cadeia de `beq`.
- **C116 — campo relido e regravado igual (`FUN_00106648`, 0x00106648; 10):** `lh`/`sh` do mesmo campo seguido de nova leitura: um setter inline `setLabel(e, e->label)`. A atribuição direta `e->label = e->label` é apagada pelo compilador.
- **C117 — arredondamento em dois comandos (`FUN_0017b670`, 0x0017B670, 7; `FUN_0017b938`, 0x0017B938, 17):** `addiu -1` antes do `addu` com o alinhamento: `m = x - 1; m += align; r = m / align * align;`. Numa expressão só, o compilador reassocia para `x + (align - 1)`.
- **C118 — escrita no endereço zero (`FUN_0017b670`, 0x0017B670; 5):** `sb zero,0(zero)` seguido de `move v0,zero`: `*(u8 *)0 = 0;` sem `volatile`.
- **C119 — `s16` empacotado comparado sem sinal (`FUN_003230d0`, 0x003230D0, `amx_Init`; 7):** `andi 0xffff` direto depois de montar o `s16`: `(u16)hdr->defsize != 24`. Completa C70.
- **C120 — array aberto para escapar do `gp` (`FUN_001ab698`, 0x001AB698; 5):** `lui`/`ld` num global de 8 bytes: `extern s64 D_x[];` e usar `D_x[0]`. Mesmo mecanismo de C104.
- **C121 — `asm` vazio segurando um ponteiro (`FUN_0017b938`, 0x0017B938; 34):** `node` calculado antes do arredondamento, mas o original só o materializa depois: `asm("" : "=r"(node) : "0"(node));` logo após o cálculo. Não muda o código no port.

As entradas C112–C121 saem de funções com 0 diferenças no `watch_diff`, ainda sem confirmação do build byte a byte.

### Fluxo que funcionou

1. Rascunho escrito do asm quando o m2c erra; depois o watch_diff na bancada.
2. Iterar formas num comparador fora da bancada (`watch_diff.Target` com `build=` numa pasta temporária), gerando dezenas de variantes por script.
3. Se nada no C mexe na ordem: ler os dumps (C21) para achar o que falta (prioridade, peso, alocação).
4. Testar construções C++ em lote no g++ 2.95 (`.cpp` com `extern "C"`, `-fno-exceptions`) e trazer a que casar para C.
5. Portabilidade: `python decomp/tools/check_portability.py --src <pasta temporária com o .c>`.
6. Salvar na bancada pela API: `POST /api/save` com `{name, text, flags}` e o cabeçalho `X-Bancada: 1` (sem ele a resposta é `recusado`).

- **C70. Campos desalinhados de estrutura do Pawn/AMX (`FUN_00323480`, 0x00323480, `amx_NumPublics`):** `lwl`/`lwr` para cada `s32` e dois `lbu` + `dsll 8`/`or` para um `s16` = `AMX` e `AMX_HEADER` declarados com `__attribute__((packed))` (o `defsize` fica em +0xA e as tabelas a partir de +0xC), e `*n = (unsigned)((hdr->natives - hdr->publics) / hdr->defsize)`. Sem o `packed`, 22 diferenças. Vale tentar nas outras funções de `amx.c`, a partir do código público da CompuPhase (hipótese). Passa na portabilidade; 25/25 no `watch_diff`, ainda sem confirmação do build byte a byte.

- **C71. Zero `float` gravado por `swc1 $f0` em vez de `sw zero` (`FUN_00329640`, 0x00329640, construtor de matriz 2×3 identidade):** `mtc1 zero,$f0` seguido de vários `swc1 $f0` = atribuição encadeada (`self->b = self->c = 0.0f; ... self->tx = self->ty = 0.0f;`). Com um comando por campo (também dentro de um setter `inline`), sai `sw zero` e ficam 10 diferenças. A posição de cada cadeia entre os outros stores muda a ordem final (6 diferenças com as quatro numa cadeia só). 11/11 no `watch_diff`, passa na portabilidade, ainda sem confirmação do build byte a byte.

- **C83 — bibliotecas do compilador da Sony: perfil `sony-2.9-991111-01 -O2 -G0` (`FUN_003459c0`, `FUN_0036e610`, `FUN_00350a48`, 14/12/2026):** flags que começam pelo id de um compilador Sony usam o `cc1` **e o `as`** do mesmo pacote, via WSL; vale em `--flags`, na lista da bancada e em `function_flags.tsv`. Sintomas no original: registradores salvos com `sd` (não `sq`) em função de biblioteca, fora da faixa do jogo (`FUN_003459c0` é fp-bit da libgcc, fora da faixa da libm). Com o 2.95 do SN as três ficam em 9, 28 e 16 diferenças. O montador importa: com o `ps2eeas` do SN, a `FUN_0036e610` ganha um `nop` entre `mtc1` e `c.lt.s` (3 diferenças). Fontes: `fp-bit.c` (os predicados `isnan`/`iszero`/`isinf` como `static __inline__` e `class` como `enum` dão `xori` + `beqz` e `sltiu`; a união só com float vira `typedef f32`, senão o float passa por `mfc1`), `wf_sqrt.c` da newlib (`_LIB_VERSION` é `const`; chamar `__extendsfdf2`/`__truncdfsf2` pelos nomes do jogo, `FUN_00345a88`/`FUN_00345798`) e um `printf` variádico (`va_list` = `__builtin_next_arg(last) - 56`). Confirmado no build completo do merge de 14/12 (`620ca70`): SHA-256 idêntico com e sem C e nos dois testes de deslocamento.

## Regras do build para raiz e divisão (`probe_compile.py`)

As duas são aplicadas no assembly do cc1 junto com a `loop6`, antes do ps2eeas, no build, no `diff_function.py`, no permuter e no `match_newlib.py`.

- **`sqrtf-name`:** o cc1 só embute `sqrt.s` (com a chamada de reserva para número negativo) quando a função se chama `sqrtf`; no jogo ela é a `FUN_0036e610`. Em `jal`/`j`, o nome exato `sqrtf` vira `FUN_0036e610`. Assembly que define a própria `sqrtf` não é tocado.
- **`fdiv-block-start`:** no executável original nenhum `div.s`/`sqrt.s`/`rsqrt.s` está nas duas primeiras instruções de um bloco (depois de um rótulo ou do delay slot de um desvio); `tests/test_fdiv_block_start.py` confere isso no asm inteiro. O build completa com `nop`s até 2 instruções. Chamada (`jal`) e entrada de função não abrem bloco. Os casos com "3 `nop`s" são o delay slot de um `jal` mais os 2 da regra. Provas: `FUN_00109f40` (depois de rótulo) e o build inteiro com o mesmo SHA-256. Hipótese ainda sem prova em C: o caso logo depois de um desvio sem rótulo. Se uma macro de duas palavras puder estar no começo do bloco, o build não completa (erra para o lado de não casar).
- **limite conhecido, `dli` de 64 bits em laço curto** (`FUN_00325e48`, 0x00325E48, 14/12/2026; ainda não corrigido): `pad_short_loops` conta `dli $r,0x00ffffffff000000` como uma instrução, mas o montador a expande em várias, e sai um `nop` a mais (6 diferenças no watch_diff; contando a expansão, 0).
- **`extern-array-global`** (lote `20261209-162443-001-pequenas-uso`): uma global externa declarada como escalar (`extern s32 D_x;`, usada com `&D_x`) gera, sob `-Os -G8`, outra ordem de cargas e de `lui` do que o alvo. Declarada como array (`extern char D_x[];`, lida por `*(int *)D_x` e passada como `char *`), a mesma função casa. Prova: `FUN_003949c0` (`match.c`, casa) e `contrast.c` (forma escalar, não casa; `FUN_0039a480` segue o padrão do `match.c`). Entrada em `decomp/toolchain/codegen/map.tsv`.
