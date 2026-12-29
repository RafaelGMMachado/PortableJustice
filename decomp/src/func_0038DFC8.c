#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void StandardPlayerBot_v16(void *arg0, f32 arg1)
{
    *(f32 *)((u8 *)arg0 + 0x1F8) = arg1;
}
