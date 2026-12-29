#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct H__FUN_0025a200 { char p[12]; char *w; };
typedef struct H__FUN_0025a200 H__FUN_0025a200;
void handle_set(H__FUN_0025a200 **a0, char *a1);
void StandardTarget_v12(void *arg0, s32 arg1) {
    if (arg1 != (*(u8 *)((char *)arg0 + 0x18))) {
        handle_set(arg0 + 4, 0);
    }
    (*(u8 *)((char *)arg0 + 0x18)) = arg1;
    (*(s32 *)((char *)arg0 + 0x14)) = 0;
}
