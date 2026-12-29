/* Espaco livre: capacidade menos a soma dos tamanhos dos blocos em uso. Nomes sao hipoteses. */
#include "../include/common.h"

asm(".extern D_003F7FA4, 4");

typedef struct { s32 f0; s32 f4; s32 f8; s32 size; s32 f10; } Block;

extern s32 D_003F7FA4;
extern Block D_00697D38[];

s32 FUN_001a2eb8(void)
{
    s32 used = 0;
    s32 i;

    for (i = 0; i < D_003F7FA4; i++) {
        used += D_00697D38[i].size;
    }
    return 0x1CF2C0 - used;
}
