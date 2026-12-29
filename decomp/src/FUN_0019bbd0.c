#include "../include/common.h"

struct B { char c[0x9C4]; };

extern struct B D_00681958;
extern u16 D_003FB01C;

s32 FUN_0019bbd0(char *d)
{
    char *s = d;

    *(struct B *)d = D_00681958;
    d += 0x9C4;
    while (((u64)d & 3) != 0)
        d++;
    *(u16 *)d = D_003FB01C;
    d += 2;
    return d - s;
}
