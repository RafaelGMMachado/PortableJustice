typedef float f32;

struct S { char p[0x4]; f32 fC; };

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

void FUN_00197058(struct S *s, f32 x)
{
    s->fC = fmax_s(1.0f, fmin_s(x, 1024.0f));
}
