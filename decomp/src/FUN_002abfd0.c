#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
s32 FUN_002ac030(void **);                            /* extern */
void Swingable_v30(void *, void *);                    /* extern */

void TorcheLamp_v30(void **arg0, void *arg1) {
    void **temp_v0_2;
    void *temp_v0;
    void *temp_v1;

    Swingable_v30(arg0, arg1);
    temp_v0 = *arg0;
    temp_v0_2 = (void **)(__SIZE_TYPE__)(((struct VEnt *)temp_v0)[39].fn((char *)arg0 + ((struct VEnt *)temp_v0)[39].delta));
    temp_v1 = *temp_v0_2;
    if (((struct VEnt *)temp_v1)[8].fn((char *)temp_v0_2 + ((struct VEnt *)temp_v1)[8].delta) > 0) {
        FUN_002ac030(arg0);
    }
}