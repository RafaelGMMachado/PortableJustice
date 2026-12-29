#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void *StandardAction_v10(void *arg0)
{
    u8 *var_a1;

    var_a1 = (u8 *)arg0 + 0x1C;

    if (*(s32 *)(var_a1 + 4) != 0x7FFFFFFF)
    {
        return var_a1;
    }

    return (u8 *)arg0 + 0x08;
}
