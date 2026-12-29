#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void *ImmobileBehavior_v9(void *arg0)
{
    s8 condition;

    condition = *(s8 *)((u8 *)arg0 + 0x23C);

    if (condition == 2) {
        return (u8 *)arg0 + 0x1B8;
    }

    return (u8 *)arg0 + 0x158;
}
