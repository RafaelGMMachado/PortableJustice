#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void StandardMaster_v11(char *arg0, char *arg1) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            s32 o = j * 4 + i * 0xC;
            *(f32 *)(arg1 + o) = *(f32 *)(arg0 + o + 0x10);
        }
    }
}
