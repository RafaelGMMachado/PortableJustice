#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_002b6ab8(float *, char *);
void *StandardSteering_v5(void *arg0, s8 *arg1) {
    f32 a[4];
    f32 b[4];

    FUN_002b6ab8(a, arg1);
    FUN_002b6ab8(b, arg1);
    ((f32 *)arg0)[0] = a[0];
    ((f32 *)arg0)[1] = b[1];
    ((s32 *)arg0)[2] = 0;
    return arg0;
}
