#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

s32 sceCdReadClock(void *arg0);

s32 FUN_0031c4e0(void)
{
    u8 data[8];

    sceCdReadClock(data);

    return ((u32)data[7] << 20)
         | ((u32)data[6] << 16)
         | ((u32)data[5] << 11)
         | ((u32)data[3] << 6)
         | ((u32)data[2]);
}
