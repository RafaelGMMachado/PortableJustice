#include "../include/target_mask.h"
extern void FUN_001c9ed0(char *, int, TargetMask, int, float, float, float);
extern void FUN_00274768(char *);

int FUN_001f4d80(char *o, int a, int b, TargetMask c, int d, float unused, float range, float h)
{
    int r;
    FUN_001c9ed0(o, a, c, d, unused, range, h);
    r = 0;
    if (*(int *)(o + 0x1B4))
        r = *(int *)(*(int *)(o + 0x1B4) + 0xC);
    if (b && r)
        FUN_00274768(o);
    return r;
}
