#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
void SpellPinball_v5(void *arg0) {
    void **temp_v0_2;
    void **temp_v1;
    void *temp_v0;
    void *temp_v1_2;

    if ((*(s32 *)((char *)arg0 + 0x48)) != -1) {
        temp_v1 = (void **)(__SIZE_TYPE__)((*(s32 *)((char *)arg0 + 0x10)));
        temp_v0 = *temp_v1;
        temp_v0_2 = (void **)(__SIZE_TYPE__)(((struct VEnt *)temp_v0)[39].fn((char *)temp_v1 + ((struct VEnt *)temp_v0)[39].delta));
        temp_v1_2 = *temp_v0_2;
        ((struct VEnt *)temp_v1_2)[11].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1_2)[11].delta, 0x64323232);
    }
}