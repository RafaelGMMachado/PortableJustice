#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32;

extern char D_003EA4F8[], D_003EA508[], D_003EA518[];
extern u32 FUN_00188c60(void *);
extern void *lump_get_entry(char *, char *, s32);

void *FUN_0030a9e0(void *self, s32 flags)
{
    void *r = 0;

    if (FUN_00188c60(self) % 100 > 0x5A) {
        if (flags & 1)
            r = lump_get_entry(D_003EA4F8, D_003EA508, 1);
        else if (flags & 0x10)
            r = lump_get_entry(D_003EA4F8, D_003EA518, 1);
    }
    return r;
}
