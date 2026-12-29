#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { V2 p; f32 r; } Circle;
typedef struct { V2 pos; V2 h; V2 axis[2]; f32 r; } Obb;

static inline f32 v2_dot(const V2 *a, const V2 *b) { return a->x * b->x + a->y * b->y; }
static inline void v2_set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline void v2_sub(V2 *r, const V2 *a, const V2 *b) { v2_set(r, a->x - b->x, a->y - b->y); }
static inline f32 *v2_elem(V2 *v, s32 i) { return (f32 *)v + i; }

s32 FUN_00144548(Circle *c, Obb *b, f32 tol)
{
    V2 d, loc, n;
    f32 dist2;
    s32 i;

    v2_sub(&d, &c->p, &b->pos);
    if ((c->r + b->r) * (c->r + b->r) <= v2_dot(&d, &d) + tol)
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
    if (c->r * c->r <= dist2 + tol)
        return 0;
    return 1;
}
