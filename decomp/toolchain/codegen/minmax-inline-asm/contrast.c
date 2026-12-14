typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;

struct S { char p[8]; f32 f8; };

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

void FUN_00197080(struct S *s, f32 x)
{
    f32 v = x < 12288.0f ? x : 12288.0f;

    s->f8 = v > 1.0f ? v : 1.0f;
}
