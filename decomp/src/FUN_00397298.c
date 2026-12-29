#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern s32 D_003BF768[];

void FUN_0017c7e8(void *);
void FUN_0017c7e8(void *);

void WhiteMartianPistolParticleEffect_v1(void *arg0, s32 arg1)
{
    *(void **)((u8 *)arg0 + 0x10) = D_003BF768;

    FUN_0017c7e8(*(void **)((char *)arg0 + 0x4));

    if (arg1 & 1) {
        FUN_0017c7e8(arg0);
    }
}
