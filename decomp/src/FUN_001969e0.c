typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct T001969e0 {
    s32 a0;
    f32 a4;
    f32 a8;
    f32 aC;
    s32 a10;
    s32 a14;
    s32 a18;
    s32 a1C;
} T001969e0;

T001969e0 *FUN_001969e0(T001969e0 *p, s32 v, f32 x, f32 y) {
    s32 t;
    s32 u;
    p->a0 = v;
    p->a4 = x;
    p->a8 = y;
    t = (s32)(x * 60.0f);
    p->a10 = 0;
    p->a14 = 0;
    u = (s32)((f32)t * 0.4f);
    p->a1C = (s32)((f32)t * 0.6f);
    p->a18 = u;
    p->aC = (y * 0.7f) / (f32)u;
    return p;
}
