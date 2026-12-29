#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 FUN_00108510(s32, s32);                             /* extern */
s32 FUN_001730e0(s32, s32);                             /* extern */
s32 FUN_0017b3b0(s32);                                /* extern */
s32 GameObject_destroy(s32, s32);                             /* extern */
s32 StandardModel_destroy(s32, s32);                             /* extern */

void CheckPoint_v21(s32 arg0, s32 arg1) {
    FUN_00108510(arg0 + 0xDC, 2);
    FUN_001730e0(arg0 + 0xA0, 2);
    StandardModel_destroy(arg0 + 0x58, 2);
    GameObject_destroy(arg0, 0);
    if (arg1 & 1) {
        FUN_0017b3b0(arg0);
    }
}