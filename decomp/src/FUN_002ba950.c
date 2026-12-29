#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct O {
    char p0[4]; char h[0x10];
    s32 f14; u8 f18; char pad19[3]; u16 f1c; char pad1e[2];
    s32 f20; s16 f24;
} O;
void handle_set(void *, void *);
s32 FUN_00166820(s32);
s32 *FUN_00167240(s32);

void StandardTarget_v10(O *arg0, s32 arg1) {
    s32 *p, t;

    handle_set(&arg0->h, 0);
    arg0->f14 = 0;
    arg0->f1c |= 0x8002;
    if ((u32)(arg0->f18 - 0x40) >= 2U) {
        arg0->f18 = 0x40;
    }
    p = FUN_00167240(FUN_00166820(arg1));
    if (p != 0) {
        t = *p;
        arg0->f24 = -1;
        arg0->f20 = t;
    } else {
        arg0->f20 = 0;
    }
}
