# gameAttackResolver (`FUN_00163408`)

Resolve um ataque e aplica o dano. 6052 bytes, em asm. O nome vem da mensagem de depuração em `0x3CE458`:
`gameAttackResolver called on localstate!  address: %x  enemy: '%s'`.

Marcas: **[C]** lido no assembly; **[H]** hipótese. Nada aqui foi confirmado em execução.

## Assinatura

```c
int gameAttackResolver(
    Ator *alvo,           /* a0 */
    Ator *atacante,       /* a1, pode ser NULL */
    int flags,            /* a2 */
    /* a3: não é lido */
    float *danoFinal,     /* t0, saída opcional */
    int *saida,           /* t1, saída opcional (golpe + 0x20) */
    Vec3 *impulso,        /* t2, opcional: substitui o empurrão calculado */
    float danoMin,        /* f12 */
    float danoMax);       /* f13 */
```

Retorna 1 se o golpe foi aplicado; 0 se o alvo já estava morto, se o golpe foi bloqueado ou no caso
"localstate" (atacante com o bit 3 das flags). [C]

## Struct do golpe (na pilha, passada ao alvo)

| Desloc. | Tipo | Conteúdo |
|---|---|---|
| `+0x00` | referência de objeto | alvo (`FUN_0025a200`) |
| `+0x04` | referência de objeto | atacante |
| `+0x08` | f32 | dano, após os multiplicadores |
| `+0x0C` | f32 | dano sorteado, antes de bloqueio e multiplicadores finais |
| `+0x10` | u32 | flags do golpe |
| `+0x14` | Vec3 | impulso |
| `+0x20` | u32 | saída, devolvida em `*saida` |
| `+0x24` | u32 | iniciado com 1 |

Destruída por `FUN_00380f70(golpe, 2)`. [C]

## Campos do ator usados

| Desloc. | Conteúdo |
|---|---|
| `+0x00` | vtable |
| `+0x04` | s16, ângulo para onde olha (65536 = volta) |
| `+0x0C` | f32, altura [H] |
| `+0x2C` | nome do tipo |
| `+0x50` | u64, flags do ator (`FUN_00188fc8`) |
| `+0x368` | índice do jogador (struct em `0x6C2D60 + i*0xB8`) |
| `+0x784` | ação |

| Bit de `+0x50` | Uso |
|---:|---|
| 3 | no atacante: caso "localstate", sai |
| 20 | tem índice de jogador (herói em campo) |
| 23 | morto [H]: no começo, sai; no fim, libera a experiência |
| 31 | no atacante: é algo com dono (projétil?) [H]; usa o dono |
| 33–36 | sem nenhum deles, o alvo só recebe o golpe, sem o resto |
| 35 | lado dos heróis [H] |
| 36 | lado dos inimigos [H] |
| 42 | experiência limitada a 13 |
| 43 | sem experiência |

Métodos virtuais (deslocamento na vtable): `+0x08` posição (`Vec3 *`), `+0xF0` receber o golpe,
`+0x148` objeto cujo método `+0x58` devolve a vida [H].

## Ordem de execução [C]

1. **Multiplicadores de lado.** Alvo com bit 35: dano × `D_003F784C`. Atacante com bit 35: dano ×
   `D_003F7848` (esse fator é retirado do número mostrado na tela).
2. **Alvo morto** (bit 23): retorna 0.
3. **Cheats** [H], byte em `0x4C0120`: bit 4 e atacante bit 35, dano × 2; bit 6 e alvo bit 35, dano × 0,5.
4. **Direção:** posição do atacante menos a do alvo, só X e Y.
5. `FUN_001ccbc8` zera as reservas de dano e de energia a devolver: do alvo, se ele tiver o bit 20; e do
   atacante com bit 20 que acerta um alvo com bit 36.
6. **Fogo amigo** [H]: alvo bit 34 e atacante bit 35: dano 0.
7. **Chance do empurrão** (flags `0x0C000000`): sorteio de 0 a 99 (gerador em `0x3F7278`) contra um atributo
   do alvo. Se o sorteado for maior que o atributo, as duas flags saem; com `0x08000000`, um segundo sorteio
   que não passe do atributo deixa `0x04000000` no lugar.
8. **Sorteio do dano** entre mínimo e máximo, com o gerador em `0x3F727C`
   (`x = x * 0x19660D + 0x3C6EF35F`).
9. Atacante recebe a struct do golpe (vtable `+0x150`, depois `+0x50`).
10. **Impulso** (tabela abaixo).
11. Alvo sem bits 33–36: recebe o golpe e termina.
12. **Bloqueio**, se não houver a flag `0x20`: o alvo precisa poder bloquear e o atacante estar na frente.
    Sem a flag `0x8000`, o golpe é anulado (`BLOCKED!`, retorna 0); com ela, passa com metade do dano. Alvo
    com atributo `0x80` toca `hit_mtlplate_bludg_med.anm` (de `fx.lmp`) e solta 50 partículas.
13. **Multiplicadores finais:** flag `0x800`, × 3; alvo herói com `D_003F7598` ligado, × 0,5; alvo herói com
    `FUN_001ccca8` verdadeiro (jogador `+0x70`), × 0,6.
14. Lê a vida, entrega o golpe (vtable `+0xF0`), lê a vida de novo. `causado = (int)(antes - depois + 0.5)`.
15. Herói (ou o dono do projétil) causou dano em inimigo ainda vivo: `FUN_0016a1e8`, provável barra de vida
    do inimigo [H].
16. **Número de dano** (`FUN_00154dc8`), se a opção `D_003FA9A4` estiver ligada, o dano for pelo menos 1, sem
    a flag `0x00800000`, e o atacante for herói ou o alvo inimigo.
17. Alvo herói com dano de pelo menos 1: `FUN_001c4eb8` tira 2 pontos da barra de super.
18. **Experiência**, se o alvo morreu: lê `expPoints` do tipo em `~~MonsterList` e `FUN_00165dd8` solta as
    esferas (pequenas e grandes).

## Impulso

A direção é normalizada e invertida (empurra para longe do atacante). As forças se somam. Com `impulso`
passado pelo chamador, nada disto é usado.

Se as flags tiverem algum bit de `0x7C000000`:

| Flag | Força |
|---|---|
| `0x20000000` | 300 em X e Y, e Z = 200 |
| `0x10000000` | 1000 |
| `0x40000000` | 100 |
| `0x08000000` | 20 |
| `0x04000000` | 30 ou 10, conforme o tipo do alvo (vtable `+0x48`: 0 ou 1) |

Senão:

| Flag | Força |
|---|---:|
| `0x00010000` | 100 |
| `0x00020000` | 150 |
| `0x00040000` | 200 |
| `0x00080000` | 300 |
| `0x00100000` | 1000 |

## Funções chamadas

Já em C: `FUN_00111760`, `FUN_00111770`, `FUN_00142c98` (seno), `FUN_00142d50` (cosseno), `FUN_0015e4c0`,
`FUN_00166380`, `FUN_00166388`, `FUN_0016a1b0`, `FUN_00174b78`, `FUN_0017b380` (alocação), `FUN_00188fc8`,
`FUN_001a74d8`, `FUN_001c87a0`, `FUN_0025a200`, `FUN_0025a298`, `FUN_00380ec0` (log, vazia no jogo final),
`FUN_00380f70`.

Do jogo, ainda em asm:

| Função | Bytes | Papel |
|---|---:|---|
| `FUN_001ccca8` | 32 | jogador `+0x70` diferente de zero (quase casada, registrador) |
| `FUN_001c4eb8` | 64 | tira 2 da barra de super (pulada, registrador) |
| `FUN_001ccbc8` | 220 | zera reservas de dano e energia |
| `FUN_00165dd8` | 236 | solta esferas de experiência |
| `FUN_0025a108` | 248 | preparação antes do teste de bloqueio |
| `FUN_00176f38` | 316 | busca arquivo em pacote `.lmp` (solução em `local-data/manual/`) |
| `FUN_00154dc8` | 404 | número de dano |
| `FUN_001a43f8` | 584 | toca o efeito de impacto [H] |
| `FUN_0016a1e8` | 916 | barra de vida do inimigo [H] |
| `FUN_0018b7e0` | 1268 | cria partícula [H] |

De biblioteca: `FUN_00344f40`, `FUN_00345578`, `FUN_00345798`, `FUN_00345a88` (aritmética `double` por
software), `FUN_00346850` (`dynamic_cast` [H]), `FUN_0036d4b0` (`fmod` [H]), `FUN_0036e610` (`sqrtf`),
`FUN_00375cc8` (`sprintf`).
