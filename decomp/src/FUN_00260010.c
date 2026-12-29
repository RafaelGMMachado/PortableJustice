#include "../include/common.h"

extern s32 FUN_0025fea0(u32);
extern u32 D_004BFEC0[3][2][4];

/* Comando de script: herói da tabela [3][2][4], com os índices fora da faixa zerados. */
s32 FUN_00260010(void *amx, u32 *args)
{
    if (args[1] >= 3) {
        args[1] = 0;
    }
    if (args[2] >= 2) {
        args[2] = 0;
    }
    if (args[3] >= 4) {
        args[3] = 0;
    }
    return FUN_0025fea0(D_004BFEC0[args[1]][args[2]][args[3]]);
}
