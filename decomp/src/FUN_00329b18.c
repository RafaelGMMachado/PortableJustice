#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; int (*fn)(); };
void FMorph_v2(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    (*(void * *)((char *)arg0 + 0x38)) = 0;
    temp_v1 = (*(void * *)((char *)arg0 + 0x1C8));
    temp_v0 = (*(void * *)((char *)temp_v1 + 0x2C));
    ((struct VEnt *)temp_v0)[2].fn((char *)temp_v1 + ((struct VEnt *)temp_v0)[2].delta);
}