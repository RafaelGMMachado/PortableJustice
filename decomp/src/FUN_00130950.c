#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; char p4[0x780]; s32 f784; } Obj;
typedef struct Fx { s32 on; void *h; } Fx;
typedef union Bits { u32 w; struct { u32 ativo : 1; u32 resta : 3; } b; } Bits;
typedef struct Self {
    s32 f0;
    s32 handle;      /* 0x04 */
    VEnt *vt;        /* 0x08 */
    Bits flags;      /* 0x0C */
    Fx fx;           /* 0x10 */
    char f18[4];
} Self;

extern u32 D_003F7278;
extern char D_004D52B8[];
extern char D_004D5310[];
extern char D_004D5368[];
extern V3 D_004D5838;

extern void *handle_target(s32 *);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(void *);
extern void *FUN_0018ac88(void);
extern void FUN_0018ad50(void *);
extern void FUN_0018adc8(void *, void *);
extern void FUN_0018ad88(void *);

static inline s32 eq(s32 a, s32 b) { return a == b; }

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 vint(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vfloat(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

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
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_norm(V3 *out, V3 *v0)
{
    V3 *v = v0;
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline void link(void *o, const V3 *from, const V3 *dir)
{
    V3 x = *from, y = *dir;

    FUN_00143180(o, &x, &y, 1.0f);
}

/* Efeito preso ao alvo; no estagio 0xF vira uma explosao de estilhacos (nomes sao hipoteses). */
s32 EffectZatannaBlock_v2(Self *self)
{
    s32 *h = &self->handle;
    Obj *o = handle_target(h);
    V3 v, up;

    if (!(self->flags.b.ativo && eq(o->f784, 0xF))) {
        if (!FUN_0018af88(self->fx.h)) {
            if (self) {
                VEnt *e = &self->vt[21];

                ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
            }
            return 0;
        }
        v = *(V3 *)vptr(handle_target(h), 1);
        v.z += vfloat(handle_target(h), 7) * 0.5f;
        v3_set(&up, 0.0f, 1.0f, 0.0f);
        link(self->f18, &v, &up);
        return 1;
    }
    {
        V3 t, r;
        Fx *fx;
        f32 c, s, raio, alt;
        s32 i;

        v = *(V3 *)vptr(handle_target(h), 1);
        v.z += vfloat(handle_target(h), 7) * 0.5f;
        v3_set(&up, 0.0f, 1.0f, 0.0f);
        link(self->f18, &v, &up);
        fx = &self->fx;
        if (!FUN_0018af88(fx->h)) {
            fx->h = FUN_0018ac88();
            self->fx.on = 1;
        }
        FUN_0018ad50(fx->h);
        FUN_0018adc8(fx->h, self->f18);
        c = FUN_00142c98(vint(handle_target(h), 3));
        s = FUN_00142d50(vint(handle_target(h), 3));
        v3_set(&up, c, s, 0.0f);
        raio = vfloat(handle_target(h), 5) * 2.0f;
        alt = vfloat(handle_target(h), 7);
        for (i = 0x95; i >= 0; i--) {
            randdir(&r);
            v3_norm(&t, &r);
            if (t.x * up.x + t.y * up.y + t.z * up.z < 0.0f) {
                v3_set(&r, -t.x, -t.y, -t.z);
                t = r;
            }
            t.x *= raio;
            t.y *= raio;
            t.z *= alt;
            if (!(self->flags.w & 0xE)) {
                particle_add(D_004D52B8, &t, &D_004D5838, 0.0f);
            } else {
                V3 *pt = &t;

                particle_add(D_004D5310, pt, &D_004D5838, 0.0f);
                v3_set(&r, 0.0f, 0.0f, 20.0f);
                particle_add(D_004D5368, pt, &r, 0.0f);
            }
        }
        if (self->flags.w & 0xE)
            self->flags.b.resta--;
        FUN_0018ad88(fx->h);
    }
    return 1;
}
