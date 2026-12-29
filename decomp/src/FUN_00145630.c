/* Intersecao de um segmento (origem + direcao) com um circulo: devolve 1 se houver toque em t <= 1
   e grava o menor t nao negativo em *out. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { V2 pos; V2 dir; } Seg;
typedef struct { f32 x, y, r; } Circle;

extern f32 sqrtf(f32);

static inline f32 v2_dot(V2 *a, V2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline s32 quad(f32 a, f32 b, f32 disc, f32 *t)
{
    f32 inv;
    f32 t0;
    f32 t1;

    disc = sqrtf(disc);
    inv = 1.0f / (a + a);
    t0 = (-b - disc) * inv;
    t1 = (-b + disc) * inv;

    *t = -1.0f;
    if (t0 < 0.0f) {
        if (t1 < 0.0f) {
            return 0;
        }
        *t = t1;
    } else {
        if (t1 < 0.0f) {
            *t = t0;
        } else {
            *t = fmin_(t0, t1);
        }
    }
    return 1;
}

s32 FUN_00145630(Seg *seg, Circle *c, f32 *out)
{
    V2 d;
    V2 dir;
    V2 d2;
    f32 a;
    f32 b;
    f32 disc;
    f32 t;
    s32 hit;

    d.x = seg->pos.x - c->x;
    d.y = seg->pos.y - c->y;
    dir = seg->dir;
    a = v2_dot(&dir, &dir);
    if (__builtin_fabsf(a) < 0.0001f) {
        return 0;
    }
    d2.x = d.x * 2.0f;
    d2.y = d.y * 2.0f;
    b = v2_dot(&d2, &dir);
    disc = b * b - a * 4.0f * (v2_dot(&d, &d) - c->r * c->r);
    if (disc < 0.00001f) {
        return 0;
    }
    if (!quad(a, b, disc, &t)) {
        return 0;
    }
    if (out != 0) {
        *out = t;
    }
    hit = 1;
    if (t > 1.0f) {
        hit = 0;
    }
    return hit;
}
