#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
void AnimationOnlyAction_v14(void *arg0, s32 arg1, s32 arg2) {
    void **temp_t0;
    void *temp_v0;

    temp_t0 = (*(void * *)((char *)arg0 + 0x4));
    temp_v0 = *temp_t0;
    ((struct VEnt *)temp_v0)[3].fn((char *)temp_t0 + ((struct VEnt *)temp_v0)[3].delta, 0, arg1, (arg2 & 0xFFFF) | 2);
}