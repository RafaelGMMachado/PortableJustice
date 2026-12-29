#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 list_free_all(s32);                                /* extern */
s32 FUN_0017b3b0(s32);                                /* extern */
s32 GameObject_destroy(s32, s32);                             /* extern */
s32 StandardExternalForce_destroy(s32, s32);                             /* extern */

void Projectile_v21(s32 arg0, s32 arg1) {
    StandardExternalForce_destroy(arg0 + 0x5C, 2);
    list_free_all(arg0 + 0x58);
    GameObject_destroy(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}