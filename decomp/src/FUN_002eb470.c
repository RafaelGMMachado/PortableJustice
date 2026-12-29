#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
s32 ScriptActor_v24(void *);                                 /* extern */

void boss_KillerFrost_v24(void **arg0) {
    void **temp_v0_2;
    void *temp_v0;
    void *temp_v1;

    ScriptActor_v24(arg0);
    temp_v0 = *arg0;
    temp_v0_2 = ((struct VEnt *)temp_v0)[39].fn((char *)arg0 + ((struct VEnt *)temp_v0)[39].delta);
    temp_v1 = *temp_v0_2;
    ((struct VEnt *)temp_v1)[13].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[13].delta, 0x20643232);
}