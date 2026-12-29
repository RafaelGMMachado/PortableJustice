#include "../include/common.h"

extern s32 D_003FB96C;
extern s32 D_006C74B0[];
extern s32 FUN_0025a358(s32);

/* Comando de script: devolve o próximo objeto da última lista (0 no fim). */
s32 FUN_00260580(void)
{
    if (D_003FB96C < 0x5F && D_006C74B0[D_003FB96C] != 0) {
        D_003FB96C++;
        return FUN_0025a358(D_006C74B0[D_003FB96C]);
    }
    return 0;
}
