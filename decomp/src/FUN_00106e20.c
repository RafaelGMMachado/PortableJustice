#include "../include/common.h"

extern struct { u32 seed; } D_003F7278;
extern f32 D_004BFB78[];

static inline s32 rnd(s32 n)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (s32)(D_003F7278.seed >> 16) % n;
}


f32 FUN_00106e20(void *self, s32 spread)
{
    s32 i;
    f32 v;

    i = 0;
    if (spread > 0)
        i = rnd(spread * 2 + 1) - spread * 2;
    i += 0x40;
    if (i < 0)
        i = 0;
    if (i > 0x7F)
        i = 0x7F;
    v = D_004BFB78[i];
    if (v < 0.0f)
        v = 0.0f;
    if (v > 1.0f)
        v = 1.0f;
    return v;
}
