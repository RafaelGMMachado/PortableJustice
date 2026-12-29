#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void debug_print(s32, char *, ...);
s32 FUN_001aa3b0(s32, s32);
extern char D_003D4C08[];

void FUN_001acf48(void *arg0) {
    s32 i;
    for (i = 7; i < 15; i++) {
        debug_print(0x40000, D_003D4C08, i);
        FUN_001aa3b0(i, 5);
    }
}
