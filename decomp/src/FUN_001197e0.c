#include "../include/common.h"

extern s64 D_003A5450[];

void FUN_001197e0(s32 i)
{
    D_003A5450[i / 32] |= 1 << (i & 0x1F);
}
