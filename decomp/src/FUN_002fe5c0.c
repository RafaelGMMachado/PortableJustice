#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
s32 FUN_00256c10(void *, s32, s32, s32);                    /* extern */

void boss_TheKeyPortal_v24(void *arg0) {
    void **temp_v0_2;
    void **temp_v0_4;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;

    temp_v0 = (*(void * *)((char *)arg0 + 0x0));
    temp_v0_2 = ((struct VEnt *)temp_v0)[39].fn((char *)arg0 + ((struct VEnt *)temp_v0)[39].delta);
    temp_v1 = *temp_v0_2;
    ((struct VEnt *)temp_v1)[11].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[11].delta, 0x96C84646);
    if ((*(void * *)((char *)arg0 + 0xFC)) == 0) {
        temp_v0_3 = (*(void * *)((char *)arg0 + 0x0));
        temp_v0_4 = ((struct VEnt *)temp_v0_3)[42].fn((char *)arg0 + ((struct VEnt *)temp_v0_3)[42].delta);
        temp_v1_2 = *temp_v0_4;
        ((struct VEnt *)temp_v1_2)[7].fn((char *)temp_v0_4 + ((struct VEnt *)temp_v1_2)[7].delta);
        FUN_00256c10(arg0, 0, 1, 1);
    }
}