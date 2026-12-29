#include "../include/ee_abi.h"
typedef signed short s16; typedef int s32;
asm(".extern D_003F7850, 4");
typedef struct V3 { s32 x; s32 y; s32 z; } V3;
extern s32 D_003F7850;
extern void *D_00575530[];
extern void *FUN_0017b380(s32);
extern void *FUN_00167270(void *, V3 *, s16, s32);

void FUN_001666a8(BYREF_PARAM(V3, pos), s16 a1, s32 a2)
{ BYREF_LOCAL(V3, pos)
    void **slot = &D_00575530[D_003F7850++];

    *slot = FUN_00167270(FUN_0017b380(0x18), &pos, a1, a2);
}
