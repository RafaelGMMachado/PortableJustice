#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017b3b0(s32);                                /* extern */
s32 SimpleBehavior_destroy(s32, s32);                             /* extern */
s32 ModelEffectActor_destroy(s32, s32);                             /* extern */

void BigFan_v21(s32 arg0, s32 arg1) {
    SimpleBehavior_destroy(arg0 + 0x98, 2);
    ModelEffectActor_destroy(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}