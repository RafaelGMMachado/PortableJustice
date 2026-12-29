#include "../include/ee_abi.h"
typedef unsigned char u8; typedef signed int s32; typedef float f32;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 v[8]; } Col8;
typedef struct { V3 dir; u8 pad[0x18]; Col8 c0; Col8 c1; s32 kind; } Light;

extern Light D_00576068;
extern Light D_005760A0;
asm(".extern D_003F7B04, 4");
extern s32 D_003F7B04;

void FUN_00172ac0(V3 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void FUN_00172c30(BYREF_PARAM(V3, dir), s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 kind)
{ BYREF_LOCAL(V3, dir)
    if (D_003F7B04 <= 0) {
        D_003F7B04++;
        D_005760A0 = D_00576068;
        FUN_00172ac0(&dir, a, b, c, d, e, f, g, h, kind);
    }
}
