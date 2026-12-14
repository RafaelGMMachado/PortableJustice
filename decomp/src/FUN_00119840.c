#include "../include/common.h"

extern u64 D_003A5450[];

s32 FUN_00119840(s32 arg0)
{
    s32 index;
    s32 shift;
    s64 flags;
    s64 mask;

    index = (arg0 > -1) ? arg0 : (arg0 + 0x1F);

    flags = (s64)D_003A5450[index >> 5];

    shift = arg0 & 0x1F;
    mask = 1 << shift;

    return (flags & mask) != 0;
}
