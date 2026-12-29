#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern f32 D_003A5CD0[];
void FUN_001a2f90(f32);

static inline f32 fmax_s(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline f32 fmin_s(f32 a, f32 b) {
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b) : "memory");
#else
    r = b < a ? b : a;
#endif
    return r;
}

void stream_set_volume(s32 arg0, f32 arg1) {
    f32 x;
    f32 *slot;

    x = arg1;
    if (arg0 == 2) {
        x = x * 0.4249959886074066f;
    } else if (arg0 == 0) {
        x = x * 0.7889959812164307f;
    } else {
        x = x * 1.109948992729187f;
    }
    x = fmax_s(0.0f, x);
    x = fmin_s(1.0f, x);
    slot = &D_003A5CD0[arg0];
    if (x != *slot) {
        *slot = x;
        FUN_001a2f90(x);
    }
}
