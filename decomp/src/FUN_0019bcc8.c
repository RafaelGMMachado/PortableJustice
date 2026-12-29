#include "../include/common.h"

struct B { char c[0x9C4]; };

extern struct B D_00681958;
extern s16 D_003FB01C;

s32 FUN_0019bcc8(char *d)
{
    char *s = d;
    s32 t;

    D_00681958 = *(struct B *)d;
    d += 0x9C4;
    while (((u64)d & 3) != 0)
        d++;
    d += 2;
    t = *(s16 *)(d - 2);
    D_003FB01C = t;
    return d - s;
}
