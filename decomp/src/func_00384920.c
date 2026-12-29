
#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

void FUN_0017b3b0(s8 *arg0);
void GameObject_destroy(char *a0, int a1);

void GlowingShaft_v21(s8 *arg0, s32 arg1)
{
    GameObject_destroy((char *)arg0, 0);

    if (arg1 & 1)
    {
        FUN_0017b3b0(arg0);
    }
}
