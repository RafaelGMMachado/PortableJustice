
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

int screen_width(void);
float FUN_0031c490(void);

s32 screen_safe_right(void)
{
    f32 var_f0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s1;

    temp_s1 = screen_width();
    temp_s0 = screen_width();

    if (((f32)temp_s0 * FUN_0031c490()) >= 0.0f)
    {
        temp_s0_2 = screen_width();

        var_f0 = ((f32)temp_s0_2 * FUN_0031c490()) + 0.5f;
    }
    else
    {
        temp_s0_3 = screen_width();

        var_f0 = ((f32)temp_s0_3 * FUN_0031c490()) - 0.5f;
    }

    return temp_s1 - (s32)var_f0;
}
