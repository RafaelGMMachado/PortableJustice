/* FUN_001750a8: sobe a marca de todas as fases carregadas ate mark, no minimo. */
#include "../include/common.h"

asm(".extern D_003F7B28, 4");

typedef struct Level {
    char pad0[0x20];
    s32 mark;
    char pad24[4];
} Level;

extern s32 D_003F7B28;
extern Level D_005ADA50[];
extern void FUN_001a2e68(s32 mark);

void FUN_001750a8(s32 mark)
{
    s32 i;

    for (i = 0; i < D_003F7B28; i++) {
        if (D_005ADA50[i].mark < mark) {
            D_005ADA50[i].mark = mark;
        }
    }
    FUN_001a2e68(mark);
}
