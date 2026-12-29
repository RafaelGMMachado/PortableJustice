#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
extern u8 D_003F9C60[], D_003F9C70[], D_003E90D8[];
void *lump_get_entry(void *, void *, s32);

void *FUN_002fab70(void *self, u32 flags) {
    void *r;
    if (flags & 0x4000000)
        r = lump_get_entry(D_003F9C60, D_003F9C70, 1);
    else
        r = lump_get_entry(D_003F9C60, D_003E90D8, 1);
    return r;
}
