#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef long long s64;
typedef struct { char b[8]; } U8x;
struct C { U8x v; s32 x; };
struct A { s32 pad; s32 h; struct C c; s32 y; u8 z; };
void handle_set(void *a0, char *a1);
void StandardTarget_v7(struct A *arg0, struct C *arg1) {
    handle_set(&arg0->h, 0);
    arg0->c = *arg1;
    arg0->y = 1;
    arg0->z = 0;
}
