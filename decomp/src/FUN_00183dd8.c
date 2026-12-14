#include "../include/common.h"

extern s32 D_003FAF78;
extern s32 D_005EBA28[];
extern s32 D_005EC228[];

void FUN_00183dd8(void)
{
    s32 i;

    D_003FAF78 = 0;
    i = 0;
    do {
        D_005EBA28[i] = 0;
        D_005EC228[i] = 0;
        i++;
    } while (i < 0x200);
}
