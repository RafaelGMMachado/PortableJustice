#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
extern s32 D_006C7EC8[];
extern V3 D_004D5838[];
void FUN_001552e0(BYREF(V3), f32, s32, s32, s32 *, V3 *);
void ParademonProjectileEffect_v5(void *arg0, V3 *arg1) {
    V3 v = *arg1;
    FUN_001552e0(BYREF_ARG(v), 4.5f, 0xF, 0x1E, D_006C7EC8, D_004D5838);
}
