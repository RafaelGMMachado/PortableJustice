#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 handle_target(s32);                              /* extern */

s32 ScientificTank_v25(s32 arg0, s32 arg1) {
    if (arg1 == handle_target(arg0 + 0x158)) {
        return 1;
    }
    return arg1 == handle_target(arg0 + 0x15C);
}