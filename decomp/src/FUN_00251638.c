#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 actor_get_flags(s32);                              /* extern */
s32 handle_set(s32, s32);                           /* extern */

void FUN_00251638(s32 arg0, s32 arg1) {
    if ((arg1 != 0) && (actor_get_flags(arg1) & 0x100000)) {
        handle_set(arg0 + 0x34, 0);
        return;
    }
    handle_set(arg0 + 0x34, arg1);
}