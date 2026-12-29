/* Sobreposição 2D entre um círculo e uma caixa orientada; em out vai o deslocamento que os separa. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { V2 p; f32 r; } Circle;
typedef struct { V2 pos; V2 h; V2 axis[2]; f32 r; } Obb;

extern f32 sqrtf(f32);
extern s32 lib_fixunssfsi(f32);

static inline f32 v2_dot(const V2 *a, const V2 *b) { return a->x * b->x + a->y * b->y; }
static inline void v2_set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline void v2_sub(V2 *r, const V2 *a, const V2 *b) { v2_set(r, a->x - b->x, a->y - b->y); }
static inline void v2_scale(V2 *v, f32 s) { v->x *= s; v->y *= s; }
static inline f32 *v2_elem(V2 *v, s32 i) { return (f32 *)v + i; }

static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v2_normalize(V2 *r, V2 *v)
{
    v2_scale(v, invsqrt(v->x * v->x + v->y * v->y));
    *r = *v;
}

s32 FUN_00144680(Circle *c, Obb *b, V2 *out)
{
    V2 d, loc, n, t, e;
    f32 dist2;
    s32 i;

    v2_sub(&d, &c->p, &b->pos);
    if ((c->r + b->r) * (c->r + b->r) <= v2_dot(&d, &d) + 0.001f)
        return 0;
    v2_set(&loc, v2_dot(&d, &b->axis[0]), v2_dot(&d, &b->axis[1]));
    dist2 = 0.0f;
    v2_set(&n, 0.0f, 0.0f);
    for (i = 0; i < 2; i++) {
        f32 h = *v2_elem(&b->h, i);
        f32 v = *v2_elem(&loc, i);

        if (v < -h) {
            f32 k = v + h;
            *v2_elem(&n, i) = -1.0f;
            dist2 += k * k;
        } else if (h < v) {
            f32 k = v - h;
            *v2_elem(&n, i) = 1.0f;
            dist2 += k * k;
        }
    }
    if (dist2 + 0.001f >= c->r * c->r)
        return 0;
    if (!out)
        return 1;
    if (dist2 == 0.0f) {
        s32 j;

        dist2 = 1e8f;
        for (j = 0; j < 2; j++) {
            f32 h, v, hi, pen;

            pen = 0.0f;
            v2_set(&t, pen, pen);
            v = *v2_elem(&loc, j);
            h = *v2_elem(&b->h, j);
            hi = h - v;
            pen = v + h;
            if (pen < hi) {
                *v2_elem(&t, j) = -1.0f;
            } else {
                *v2_elem(&t, j) = 1.0f;
                pen = hi;
            }
            if (pen < dist2) {
                n = t;
                dist2 = pen;
            }
        }
        v2_scale(&n, c->r + dist2);
    } else {
        f32 len = sqrtf(dist2);

        if (n.x != 0.0f && n.y != 0.0f) {
            v2_set(&e, loc.x - n.x * b->h.x, loc.y - n.y * b->h.y);
            v2_normalize(&t, &e);
            n = t;
        }
        v2_scale(&n, c->r - len);
    }
    v2_set(&t, n.x * b->axis[0].x + n.y * b->axis[1].x, n.x * b->axis[0].y + n.y * b->axis[1].y);
    n = t;
    *out = n;
    return 1;
}
