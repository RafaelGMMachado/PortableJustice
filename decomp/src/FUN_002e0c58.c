#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_002e0c58: efeito girando em volta do ator (raios, anel e raio para dentro). */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Self {
    VE *vt;                 /* 0x000 */
    char p4[0x18C];
    s32 f190;               /* 0x190 */
} Self;

extern s32 D_003F736C;
extern const f32 D_003FBC64;
extern char D_006CBF48[];
extern char D_006CBFA0[];
extern char D_006CBFF8[];
extern char D_006CC050[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00188c60(Self *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline V3 *posicao(Self *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_neg(V3 *r, V3 *a)
{
    v3_set(r, -a->x, -a->y, -a->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    v3_scale(v, rsqrtf(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}

void FUN_002e0c58(Self *self)
{
    V3 v0;
    V3 v1;
    V3 v2;
    V3 v3;
    V3 pos;
    V3 a;
    V3 b;
    V3 c;
    V3 dir;
    V3 tmp;
    s32 t = D_003F736C % 60;
    f32 k = 1.0f;
    s32 ang;
    s32 i;

    ang = t * 0xFFFE / 60;
    v3_set(&v0, 0.0f, 0.0f, 0.0f);
    v0.x = FUN_00142c98(ang);
    v0.y = FUN_00142d50(ang);
    v3_scale(&v0, 20.0f);
    v3_neg(&v1, &v0);
    v3_set(&v2, v0.y, -v0.x, 0.0f);
    v3_neg(&v3, &v2);
    pos = *posicao(self);
    if (self->f190 != 0)
        k = 0.8f;
    v3_scale(&v0, k);
    v3_scale(&v2, k);
    v3_scale(&v1, k);
    v3_scale(&v3, k);
    if (!(t & 1)) {
        particle_add(D_006CBF48, &pos, &v0, 0.0f);
        particle_add(D_006CBF48, &pos, &v1, 0.0f);
    } else {
        particle_add(D_006CBFA0, &pos, &v2, 0.0f);
        particle_add(D_006CBFA0, &pos, &v3, 0.0f);
    }
    for (i = 4; i >= 0; i--) {
        f32 r = k * 66.0f;
        s32 g = FUN_00188c60(self);
        f32 cx = FUN_00142c98(g) * r;
        f32 sy = FUN_00142d50(g) * r;
        V3 *p = posicao(self);

        v3_set(&b, 0.0f, 0.0f, 0.0f);
        b.x = cx;
        b.y = sy;
        v3_add(&a, p, &b);
        v3_set(&b, 0.0f, 0.0f, 0.0f);
        particle_add(D_006CBFF8, &a, &b, 0.0f);
    }
    {
        s32 g = FUN_00188c60(self);
        f32 cx = FUN_00142c98(g) * D_003FBC64;
        f32 sy = FUN_00142d50(g) * D_003FBC64;

        v3_set(&a, cx, sy, 0.0f);
        v3_add(&c, &pos, &a);
        v3_neg(&dir, &a);
    }
    v3_scale(&dir, rsqrtf(dir.x * dir.x + dir.y * dir.y + 0.0f));
    tmp = dir;
    v3_scale(&dir, 60.0f);
    particle_add(D_006CC050, &c, &dir, 0.0f);
}
