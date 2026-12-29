/* Luz direcional de dois angulos, com a cor tremida por ruido. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Color { s16 r, g, b, a; } Color;

extern struct { s32 v; } D_003F736C;
extern f32 FUN_00143e48(s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001727f8(V3 *, Color *);
extern void FUN_00172768(V3 *, Color *);

static inline void color_set(Color *c, s16 r, s16 g, s16 b)
{
    c->r = r;
    c->g = g;
    c->b = b;
    c->a = 0;
}

static inline void color_scale(Color *c, f32 k)
{
    color_set(c, c->r * k, c->g * k, c->b * k);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_00274488(s16 yaw, s16 pitch, s16 r, s16 g, s16 b, f32 noise, s32 second)
{
    Color c;
    V3 dir;
    V3 flat;
    V3 h;
    V3 up;
    f32 k;

    color_set(&c, r, g, b);
    k = 1.0f - noise * FUN_00143e48(D_003F736C.v * 16 + 0x7EFE41);
    c.r = c.r * k;
    c.g = c.g * k;
    c.b = c.b * k;
    v3_set(&h, FUN_00142c98(yaw), FUN_00142d50(yaw), 0.0f);
    v3_scale(&flat, &h, FUN_00142c98(pitch));
    v3_set(&up, 0.0f, 0.0f, FUN_00142d50(pitch));
    v3_add(&dir, &flat, &up);
    if (second)
        FUN_001727f8(&dir, &c);
    else
        FUN_00172768(&dir, &c);
}
