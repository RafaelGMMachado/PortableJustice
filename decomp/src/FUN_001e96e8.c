typedef float f32;

struct S { char p[0x198]; int n; };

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

f32 FUN_001e96e8(struct S *s)
{
    return fmin_s(1.0f, (f32)s->n / 60.0f);
}
