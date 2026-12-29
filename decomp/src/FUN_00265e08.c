#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern s32 D_003E2D80;

s32 lib_sprintf(s8 *dst, s32 *src, s32 arg2);
s32 FUN_00188b10(void *arg0, char *arg1, int arg2);

s32 FUN_00265e08(void *arg0, s32 arg1)
{
    s8 buffer[0x20];

    lib_sprintf(
        buffer,
        &D_003E2D80,
        arg1
    );

    return FUN_00188b10(
        arg0,
        (char *)buffer,
        0
    ) != 0;
}
