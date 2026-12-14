#include "../include/common.h"
extern s64 FUN_00188fc8(char *);
extern s32 FUN_00188fd0(char *, volatile u64);

void FUN_00102420(char *o, int kind, int on)
{
    if (o != 0 && kind == 0xE) {
        if (on != 0)
            FUN_00188fd0(o, FUN_00188fc8(o) | 0x4000);
        else
            FUN_00188fd0(o, FUN_00188fc8(o) & ~0x4000);
    }
}
