#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 ScriptActor_v30(void *, void *);                     /* extern */

void boss_FlyingHead_v30(void *arg0, void *arg1) {
    s32 temp_v1;

    temp_v1 = (*(s32 *)((char *)arg1 + 0x10)) & 0xF3FFFFFF;
    (*(s32 *)((char *)arg1 + 0x10)) = temp_v1;
    if (temp_v1 & 0x7C000000) {
        (*(s32 *)((char *)arg0 + 0x4A0)) = 1;
    }
    ScriptActor_v30(arg0, arg1);
}
