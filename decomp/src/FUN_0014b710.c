/* Hipotese: desenha um quadrado girado por `angle`, num plano montado a partir de `dir`. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat { V3 a, b, c; } Mat;

extern void lib_memset(void *, s32, s32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00142c98(s32);
extern void FUN_001424a8(V3 *, Mat *, V3 *);
extern void *floor_sprite_add(void *, V3 *, V3 *, void *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *out = *v;
}

static inline void v3_cross(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

void *FUN_0014b710(void *self, V3 *dir, s16 angle, void *arg, f32 size)
{
    Mat m;
    V3 side;
    V3 p;
    V3 q;
    V3 c0;
    V3 c1;
    f32 s, c;

    lib_memset(&m, 0, 0x24);
    v3_set(&side, 0.0f, dir->z, -dir->y);
    if (side.x * side.x + side.y * side.y + side.z * side.z < 0.0001f) {
m.c.z = 0.0f;
m.c.y = 0.0f;
m.b.z = 0.0f;
m.a.y = 0.0f;
m.b.x = 0.0f;
m.a.x = 0.0f;
m.a.z = -1.0f;
m.b.y = -1.0f;
m.c.x = 1.0f;
    } else {
        v3_norm(&p, &side);
p.x = side.y * dir->z - side.z * dir->y;
p.y = side.z * dir->x - side.x * dir->z;
p.z = side.x * dir->y - side.y * dir->x;
m.a.z = p.z;
m.c.x = dir->x;
m.a.y = p.y;
m.a.x = p.x;
m.b.x = side.x;
m.b.y = side.y;
m.c.y = dir->y;
m.b.z = side.z;
m.c.z = dir->z;
    }
    v3_set(&p, 0.0f, 0.0f, 0.0f);
    v3_set(&q, 0.0f, 0.0f, 0.0f);
    s = FUN_00142d50(angle) * size;
    c = FUN_00142c98(angle) * size;
    v3_set(&c0, -c - s, -s + c, 0.0f);
    v3_set(&c1, c - s, s + c, 0.0f);
    FUN_001424a8(&p, &m, &c0);
    {
    V3 *pq = &q;
    __asm__("" : "=r"(pq) : "0"(pq)); /* sem codigo: so ordem do escalonador (move a0 no delay slot) */
    FUN_001424a8(pq, &m, &c1);
    return floor_sprite_add(self, &p, pq, arg);
    }
}
