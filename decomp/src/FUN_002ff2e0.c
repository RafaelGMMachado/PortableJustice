#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    VE *vt;
    s16 ang;
} Obj;

extern u32 D_003F7278;
extern s32 D_003F7EA8;
extern char D_006CCC78[];
extern char D_006CCD28[];
extern V3 D_004D5838;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(Obj *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline V3 *vpos(Obj *o)
{
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 valtura(Obj *o)
{
    VE *e = &o->vt[7];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vraio(Obj *o)
{
    VE *e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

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

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* Estilhacos: nuvem aleatoria a meia altura e uma fileira ao lado (nomes sao hipoteses). */
void FUN_002ff2e0(Obj *self, s32 solta)
{
    V3 p, v, t, r, side;
    V3 *pr;
    V3 *pos;
    s32 i, j;

    D_003F7EA8 = 0;
    p = *vpos(self);
    p.z += valtura(self) * 0.5f;
    if (solta) {
        for (i = 0x1D; i >= 0; i--) {
            f32 speed = FUN_00188c88(self) * 10.0f + 10.0f;

            pr = &r;
            randdir(&r);
            v3_scale(pr, invsqrt(r.x * r.x + r.y * r.y + r.z * r.z));
            t = *pr;
            v3_mul(&v, &t, speed);
            v3_sub(&t, &p, &v);
            particle_add(D_006CCD28, &t, &v, 0.0f);
        }
    }
    {
        f32 h = valtura(self) * 0.925f;
        f32 w = vraio(self) * 0.525f;

        p = *vpos(self);
        {
            f32 sn = FUN_00142d50(self->ang);
            f32 c = FUN_00142c98(self->ang);

            v3_set(&v, sn, -c, 0.0f);
        }
        side = v;
        v3_mul(&t, &side, -6.892f);
        v3_add(&p, &p, &t);
        for (j = 0xB; j >= 0; j--) {
            f32 a = FUN_00188c88(self) * h;
            f32 b = (2.0f * FUN_00188c88(self) + -1.0f) * w;

            v3_mul(&r, &v, b);
            v3_add(&t, &p, &r);
            t.z += a;
            particle_add(D_006CCC78, &t, &D_004D5838, 0.0f);
        }
    }
    D_003F7EA8 = 1;
}
