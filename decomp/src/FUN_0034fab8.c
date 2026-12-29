#include "../include/common.h"

/* 0.1, 0.1 e 1000000.0: no original são literais. O cc1 emite `li.d reg,valor` e o `as` da Sony guarda o
   valor no pool e o lê com lui/ld por $at. O asm repete essa carga citando os símbolos do jogo, porque o
   objeto não pode ter .rodata própria. */
#ifdef __mips__
#define POOL_F64(sym, value)                   \
    ({                                         \
        f64 pool_v;                            \
        __asm__ volatile(".set noat\n\tlui $1,%%hi(" #sym ")\n\tld %0,%%lo(" #sym ")($1)\n\t.set at" : "=r"(pool_v)); \
        pool_v;                                \
    })
#else
#define POOL_F64(sym, value) (value)
#endif

typedef s32 (*PutFn)(void *ctx, u32 *max, s32 c);

extern const char D_003EFFF0[];
extern const char D_003EFFF8[];
extern const char D_003F0000[];

f64 FUN_00344f98(f64 a, f64 b); /* a - b */
f64 FUN_00345000(f64 a, f64 b); /* a * b */
f64 FUN_003452a8(f64 a, f64 b); /* a / b */
s32 FUN_00345528(f64 a, f64 b); /* compara */
s64 FUN_0037f910(f64 d);        /* double -> s64 */
s32 FUN_0034fa28(s64 v);
s32 FUN_003509f8(PutFn put, void *ctx, u32 *max, const char *fmt, ...);

/* imprime um double em notação científica */
s32 FUN_0034fab8(PutFn put, void *ctx, u32 *max, f64 d) {
    s32 total = 0;
    s32 exp = 0;
    s32 digits;

    if (*max == 0)
        return 0;
    if (FUN_00345528(d, 0.0) < 0) {
        d = FUN_00344f98(0.0, d);
        total = 1;
        put(ctx, max, '-');
        --*max;
    }
    if (FUN_00345528(d, POOL_F64(D_003F0008, 0.1)) < 0) {
        while (FUN_00345528(d, POOL_F64(D_003F0010, 0.1)) < 0) {
            d = FUN_00345000(d, 10.0);
            exp--;
        }
    } else if (FUN_00345528(d, 1.0) >= 0) {
        while (FUN_00345528(d, 1.0) >= 0) {
            d = FUN_003452a8(d, 10.0);
            exp++;
        }
    }
    digits = FUN_0034fa28(FUN_0037f910(FUN_00345000(d, POOL_F64(D_003F0018, 1000000.0))));
    total += FUN_003509f8(put, ctx, max, D_003EFFF0, digits);
    if (exp >= 0)
        total += FUN_003509f8(put, ctx, max, D_003EFFF8, exp);
    else
        total += FUN_003509f8(put, ctx, max, D_003F0000, exp);
    return total;
}
