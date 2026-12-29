/* Inicia os heaps do jogo: o heap geral e, depois, cada heap de bloco fixo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7CB0, 4");

typedef struct Pool { char pad[0x48]; } Pool;

extern s32 D_003F7CB0;       /* numero de heaps de bloco fixo */
extern Pool D_005CE3C0[];    /* heaps de bloco fixo */
extern char D_005CE6D8[];    /* heap geral */
extern void *D_003FAEEC;     /* gancho externo */

extern void func_0017C2A0(void);
extern void FUN_00345ac8(void (*)(void));
extern void heap_init(char *, s32, s32, s32, s32, s32);
extern void FUN_0017cc90(Pool *);
extern void FUN_0017cff0(Pool *, s32);
extern void FUN_0017cd50(Pool *);

void heap_init_all(s32 a, s32 b, s32 c, s32 d)
{
    s32 i;

    FUN_00345ac8(func_0017C2A0);
    heap_init(D_005CE6D8, a, b, c, 2, d);
    for (i = 0; i < D_003F7CB0; i++) {
        Pool *p = &D_005CE3C0[i];

        FUN_0017cc90(p);
        FUN_0017cff0(p, 1);
        FUN_0017cd50(p);
    }
    D_003FAEEC = 0;
}
