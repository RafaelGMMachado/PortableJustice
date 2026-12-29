#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00256c10(s32, s32, s32, s32);                       /* extern */
s32 StandardScripting_v4(s32, s32);                           /* extern */
s32 StandardEffects_v7(s32);                                /* extern */

void TileActor_v24(s32 arg0) {
    StandardScripting_v4(arg0 + 0x2C8, arg0);
    StandardEffects_v7(arg0 + 0x328);
    FUN_00256c10(arg0, 0, 1, 1);
}