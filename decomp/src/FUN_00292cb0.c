#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct { f32 x, y, z; } V3;
extern s32 D_003FBA7C;
extern s32 D_003F736C;
extern s32 D_003FAC28;
extern f32 FUN_00142d50(s32);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);

void PlasmaBoltEffect_v4(s32 arg0, V3 *pos)
{
    V3 t;
    f32 k = (f32)(D_003F736C % D_003FBA7C) / (f32)D_003FBA7C * 32767.0f;
    f32 s = FUN_00142d50((s32)k);
    t = *pos;
    face_sprite_add(BYREF_ARG(t), -5.0f, s * 3000.0f + 10000.0f, 0x28, 0xC8, 0x28, 0x80, D_003FAC28, (s16)((f32)(D_003F736C << 9) * 3.0f), 7);
}
