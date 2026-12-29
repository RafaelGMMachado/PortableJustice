#include "../include/common.h"

extern u8 D_003F5A81[];

static inline s32 low(s32 c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

u32 FUN_0019dc38(void *self, const s8 *name, u32 length)
{
    u32 hash = 0;
    u32 i;

    for (i = 0; i < length; i++) {
        hash += low(name[i]);
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    hash += hash << 3;
    hash ^= hash >> 11;
    return hash & 0x1FF;
}
