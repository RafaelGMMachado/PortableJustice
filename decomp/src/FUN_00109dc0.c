typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

void FUN_00109dc0(void *self, f32 t) {
    u8 *o = (u8 *)self;
    f32 *arr = (f32 *)(o + 0xAC);
    s32 n50 = *(s32 *)(o + 0x50);
    s32 n54 = *(s32 *)(o + 0x54);
    f32 a0 = *(f32 *)(o + 0xA0);
    f32 a8 = *(f32 *)(o + 0xA8);
    f32 v = 1.0f - ((t - a0) / (a8 - a0));
    f32 *p50 = arr + n50;
    *(f32 *)(o + 0x7C) = t;
    arr = arr + n54;
    *(f32 *)(o + 0xC8) = v;
    *(f32 *)(o + 0xEC) = arr[0] + (p50[0] - arr[0]) * fmin_s(1.0f, *(f32 *)(o + 0x80));
}
