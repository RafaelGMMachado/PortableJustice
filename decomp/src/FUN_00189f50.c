#include "../include/common.h"

extern s8 D_003FAF90[2];

void FUN_00189f50(void)
{
    s32 i;

    for (i = 0; i < 2; i++)
        D_003FAF90[i] = i;
}
