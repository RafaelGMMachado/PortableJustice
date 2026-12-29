#include "../include/common.h"

struct S { char p[0x24]; s32 f24; char q[0x44]; f32 f6C; s32 f70; };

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

void FUN_001977c8(struct S *s, f32 x)
{
    s->f24 = 5;
    s->f6C = fmax_s(0.0f, x);
    s->f70 = 1;
}
