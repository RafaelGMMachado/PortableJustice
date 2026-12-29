/* Amostra da curva em t (0 a 1), interpolada entre os dois pontos vizinhos. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { V3 pos, dir; } Sample;
typedef struct { s32 count; f32 radius, speed, accel, unk10; Sample *samples; } Curve;
typedef struct { V3 r; s32 pad; V3 c; s32 pad2; } Tmp;

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}
static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}
static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3add(V3 *r, V3 *a, V3 *b) { v3set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }

static inline void v3sum(V3 *r, V3 *a, V3 *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }

Sample *FUN_001970f8(Sample *out, Curve *self, f32 t)
{
    Sample a;
    union { Tmp t; Sample b; } u __attribute__((aligned(16)));
    Tmp v, w, z;
    V3 *ad = &a.dir;
    s32 n = self->count - 1;
    s32 i, j;
    Sample *p, *q;
    f32 k;

    t = fmax_(0.0f, fmin_(1.0f, t)) * (f32)n;
    i = (s32)t;
    j = i + (i != n);
    t -= (f32)i;
    k = 1.0f - t;
    u.t.c = self->samples[i].pos;
    v3scale(&u.t.r, &u.t.c, k);
    v.c = self->samples[i].dir;
    v3scale(&v.r, &v.c, k);
    a.pos = u.t.r;
    a.dir = v.r;
    w.c = self->samples[j].pos;
    v3scale(&w.r, &w.c, t);
    z.c = self->samples[j].dir;
    v3scale(&z.r, &z.c, t);
    u.b.pos = w.r;
    u.b.dir = z.r;
    v3add(&v.r, &a.pos, &u.b.pos);
    v3add(&v.c, ad, &u.b.dir);
    out->pos = v.r;
    out->dir = v.c;
    return out;
}
