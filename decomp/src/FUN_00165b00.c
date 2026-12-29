#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern const V3 D_003CE768;
extern s32 FUN_0014fd40(void);
extern s32 FUN_00119690(void);

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

/* Valor de uma tabela de 3 conforme o modo, limitado a [0, 2]. */
f32 FUN_00165b00(void)
{
    V3 v = D_003CE768;
    f32 r;

    if (FUN_0014fd40())
        r = v.x;
    else if (FUN_00119690())
        r = v.y;
    else
        r = v.z;
    return fmax_(0.0f, fmin_(r, 2.0f));
}
