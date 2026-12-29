/* FUN_0022d208 (BarrierWall): projeta o objeto no plano da parede e, se cair perto, solta 20 faiscas em volta do
   ponto, presas ao plano e a altura da parede. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 delta; s16 index; void *fn; } VE;

typedef struct Obj {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
} Obj;

typedef struct Wall {
    VE *vt;                 /* 0x00 */
    s16 yaw;                /* 0x04 */
    f32 radius;             /* 0x08 */
    f32 height;             /* 0x0C */
    char p10[8];
    f32 hx, hy;             /* 0x18 */
    char p20[0x48];
    s32 start;              /* 0x68 */
    s32 time;               /* 0x6C */
    f32 health;             /* 0x70 */
    V3 normal;              /* 0x74 */
    s32 player;             /* 0x80 */
} Wall;

extern u32 D_003F7278;
extern char D_006C62D0[];
extern V3 D_004D5838;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline V3 *vpos(void *p)
{
    Obj *o = p;
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vraio(void *p)
{
    Obj *o = p;
    VE *e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 valtura(void *p)
{
    Obj *o = p;
    VE *e = &o->vt[7];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void) { return (f32)(s32)rnd() * 0.000015258789f; }

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_inc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline void v3_dec(V3 *r, V3 *a) { r->x -= a->x; r->y -= a->y; r->z -= a->z; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline f32 clampf(f32 x, f32 lo, f32 hi) { return hi < x ? hi : (x < lo ? lo : x); }

void FUN_0022d208(Wall *self, Obj *o)
{
    V3 dir;
    V3 base;
    V3 rel;
    V3 tmp;
    V3 hit;
    V3 d;
    V3 p;
    V3 t;
    V3 r;
    s32 i;

    {
        f32 c = FUN_00142c98(self->yaw);

        v3_set(&dir, c, FUN_00142d50(self->yaw), 0.0f);
    }
    {
        V3 *q = vpos(self);
        f32 k = vraio(self);

        tmp = dir;
        v3_mul(&rel, &tmp, k);
        v3_add(&base, q, &rel);
    }
    {
        V3 *q = vpos(o);

        v3_sub(&rel, q, &base);
    }
    {
        V3 *q = vpos(o);

        v3_mul(&d, &self->normal, v3_dot(&rel, &self->normal));
        v3_sub(&hit, q, &d);
    }
    hit.z += valtura(o) * 0.7f;
    {
        V3 *q = vpos(self);

        v3_sub(&d, &hit, q);
    }
    if (d.x * d.x + d.y * d.y < vraio(self) * vraio(self)) {
        for (i = 19; i >= 0; i--) {
            V3 *pr = &r;

            randdir(&r);
            v3_scale(pr, invsqrt(r.x * r.x + r.y * r.y + r.z * r.z));
            t = *pr;
            v3_mul(&p, &t, 15.0f);
            v3_mul(&t, &self->normal, v3_dot(&p, &self->normal));
            v3_dec(&p, &t);
            v3_inc(&p, &hit);
            {
                V3 *lo = vpos(self);
                V3 *hi = vpos(self);

                p.z = clampf(p.z, lo->z, hi->z + valtura(self));
            }
            {
                V3 *q = vpos(self);

                v3_sub(&t, &p, q);
                d = t;
            }
            if (d.x * d.x + d.y * d.y < vraio(self) * vraio(self))
                particle_add(D_006C62D0, &p, &D_004D5838, 0.0f);
        }
    }
}
