/* FUN_002a1bd8: construtor de um quadrilatero orientado: centro, meia largura e meia altura, e os
 * 4 cantos a partir da direcao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Quad {
    V3 pos;             /* 0x00 */
    f32 half;           /* 0x0C */
    f32 height;         /* 0x10 */
    V3 v[4];            /* 0x14 */
    s32 active;         /* 0x44 */
} Quad;

extern s32 lib_fixunssfsi(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline f32 v3_len2(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }

static inline V3 v3_normalize(V3 *v)
{
    f32 sum = v->x * v->x + v->y * v->y + v->z * v->z;
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    f32 sc = *(f32 *)&k;
    v->x = v->x * sc;
    v->y = v->y * sc;
    v->z = v->z * sc;
    return *v;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline void v3_addto(V3 *v, V3 *a)
{
    v->x = v->x + a->x;
    v->y = v->y + a->y;
    v->z = v->z + a->z;
}

static inline void v3_mul(V3 *r, V3 *v, f32 s) { v3_set(r, v->x * s, v->y * s, v->z * s); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    r->x = a->y * b->z - a->z * b->y;
    r->y = a->z * b->x - a->x * b->z;
    r->z = a->x * b->y - a->y * b->x;
}

Quad *FUN_002a1bd8(Quad *self, V3 *pos, V3 *dir, f32 half, f32 height)
{
    V3 d;
    V3 off;
    V3 c;
    V3 up;
    V3 side;
    V3 t;
    V3 *p;
    s32 i;
    V3 *u;

    v3_set(&self->pos, 0.0f, 0.0f, 0.0f);
    p = self->v;
    for (i = 3; i != -1; i--) {
        v3_set(p, 0.0f, 0.0f, 0.0f);
        p++;
    }
    self->pos = *pos;
    self->half = half;
    self->height = height;
    d = *dir;
    off = v3_normalize(&d);
    v3_scale(&d, self->half);
    v3_addto(&self->pos, &d);
    u = &up;
    up.x = 0.0f; up.y = 0.0f; u->z = 1.0f;
    v3_set(&side, 0.0f, 0.0f, 0.0f);
    v3_cross(&t, &d, u);
    side = t;
    if (v3_len2(&side) > 0.0f)
        t = v3_normalize(&side);
    c = side;
    v3_mul(&off, &c, self->half);
    v3_add(&c, &self->pos, &off);
    self->v[0] = c;
    v3_sub(&c, &self->pos, &off);
    self->v[0].z = self->v[0].z + self->height;
    self->v[1] = c;
    self->v[1].z = self->v[1].z + self->height;
    v3_add(&c, &self->pos, &off);
    self->v[2] = c;
    v3_sub(&c, &self->pos, &off);
    self->v[2].z = self->v[2].z - self->height;
    self->v[3] = c;
    self->v[3].z = self->v[3].z - self->height;
    self->active = 1;
    return self;
}
