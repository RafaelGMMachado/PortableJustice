#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_0017b3b0(s32);                                /* extern */
s32 GameObject_destroy(s32, s32);                             /* extern */
s32 StandardExternalForce_destroy(s32, s32);                             /* extern */
s32 SimpleBehavior_destroy(s32, s32);                             /* extern */
s32 StandardModel_destroy(s32, s32);                             /* extern */
s32 StandardEffects_destroy(s32, s32);                             /* extern */

void HOJGlobe_v21(s32 arg0, s32 arg1) {
    StandardEffects_destroy(arg0 + 0x2A8, 2);
    StandardModel_destroy(arg0 + 0x278, 2);
    StandardExternalForce_destroy(arg0 + 0x260, 2);
    SimpleBehavior_destroy(arg0 + 0xA4, 2);
    GameObject_destroy(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}