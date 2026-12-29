/* Recalcula os dados de um caminho de pontos: direcao, lateral, normal, distancias e curvatura.
 * Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct {
    V3 pos;
    V3 dir;   /* 0x0C */
    V3 side;  /* 0x18 */
    V3 mid;   /* 0x24 */
    f32 len;  /* 0x30 */
    f32 dist; /* 0x34 */
    f32 bend; /* 0x38 */
    s32 index;
} Point;

typedef struct Path {
    s32 f0;
    s32 count;  /* 0x04 */
    s32 closed; /* 0x08 */
    s32 fC;
    f32 total;  /* 0x10 */
    Point *points; /* 0x14 */
} Path;

extern f32 sqrtf(f32);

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

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void point_mid(V3 *t, Point *p)
{
    v3_add(t, &p->side, &p[-1].side);
    p->mid = *t;
}

static inline void v3_cross(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

static inline f32 v3_dot(const V3 *a, const V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline f32 v3_normalize(V3 *v)
{
    f32 len = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, 1.0f / len);
    return len;
}

void FUN_001676d8(Path *self)
{
    V3 up;
    V3 t;
    s32 i;

    v3_set(&up, 0.0f, 0.0f, 1.0f);
    self->total = 0.0f;
    for (i = 0; i < self->count; i++) {
        s32 next = 0;

        if (i != self->count - 1)
            next = i + 1;
        v3_sub(&self->points[i].dir, &self->points[next].pos, &self->points[i].pos);
        if (self->closed == 0 && next == 0) {
            f32 len = 0.0f;

            self->points[i].len = len;
            self->points[i].dist = self->total;
            self->total += len;
        } else {
            self->points[i].len = v3_normalize(&self->points[i].dir);
            self->points[i].dist = self->total;
            self->total += self->points[i].len;
        }
        v3_set(&t, 0.0f, 0.0f, 0.0f);
        v3_cross(&t, &self->points[i].dir, &up);
        self->points[i].side = t;
        v3_normalize(&self->points[i].side);
        if (i == 0 && self->closed == 0)
            self->points[0].mid = self->points[0].side;
        if (i == self->count - 1 && self->closed == 0) {
            self->points[i].mid = self->points[i - 1].side;
        } else if (i != 0) {
            self->points[i].bend = 1.0f - fmax_(0.0f, v3_dot(&self->points[i].side, &self->points[i - 1].side));
            point_mid(&t, &self->points[i]);
            v3_normalize(&self->points[i].mid);
        }
    }
    if (self->closed != 0) {
        self->points[0].bend =
            1.0f - fmax_(0.0f, v3_dot(&self->points[self->count - 1].side, &self->points[0].side));
        v3_add(&t, &self->points[self->count - 1].side, &self->points[0].side);
        self->points[0].mid = t;
        v3_normalize(&self->points[0].mid);
    }
}
