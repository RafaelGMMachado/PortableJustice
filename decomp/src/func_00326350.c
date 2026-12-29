#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

s32 script_float(void *arg0, void *arg1)
{
    union {
        f32 f;
        s32 s;
    } result;

    result.f = (f32)(*(s32 *)((u8 *)arg1 + 0x4));

    return result.s;
}
