#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_006C9890[];
extern char D_006C98E8[];

typedef struct Fx { s32 on; void *h; } Fx;
typedef struct Self {
    char p0[0x18];
    Fx fx;
    char f20[0x30];
    s32 f50;
} Self;

extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(void *);
extern void *FUN_0018ac88(void);
extern void FUN_0018ad50(void *);
extern void FUN_0018adc8(void *, void *);
extern void FUN_0018ad88(void *);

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

static inline void rnd_ball(V3 *out, V3 *r)
{
    r->x = 0.0f;
    r->y = 0.0f;
    r->z = 0.0f;
    do {
        r->x = 2.0f * frand() - 1.0f;
        r->y = 2.0f * frand() - 1.0f;
        r->z = 2.0f * frand() - 1.0f;
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
    *out = *r;
}

static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_norm(V3 *v) { v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z)); }

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_norm2(V3 *o, V3 *v) { v3_norm(v); *o = *v; }
static inline void v3_normo(V3 *out, V3 *v0)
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

/* Disparo/impacto com fagulhas (nomes sao hipoteses). */
void FireArrowEffect_v3(Self *self, V3 *pos, V3 *dir0)
{
    V3 dir, up, top, p, a;
    Fx *fx;

    dir = *dir0;
    v3_norm2(&up, &dir);
    v3_set(&up, 0.0f, 0.0f, 20.0f);
    v3_set(&top, 0.0f, 0.0f, 40.0f);
    v3_mul(&a, &dir, (f32)self->f50); v3_add(&p, pos, &a);
    v3_set(&a, 0.0f, 0.0f, 1.0f);
    link(self->f20, &p, &a);
    fx = &self->fx;
    if (!FUN_0018af88(fx->h)) {
        fx->h = FUN_0018ac88();
        self->fx.on = 1;
    }
    FUN_0018ad50(fx->h);
    FUN_0018adc8(fx->h, self->f20);
    {

        V3 t, b, r, rb;
        s32 i;

        randdir(&r);
        v3_normo(&t, &r);
        v3_mul(&a, &t, 2.0f);
        particle_add(D_006C9890, &a, &up, 0.0f);
        FUN_0018ad88(fx->h);
        v3_add(&a, &a, &p);
        particle_add(D_006C98E8, &a, &top, 0.0f);
        for (i = 0; i < 5; i++) {
            rnd_ball(&b, &rb);
            v3_mul(&t, &b, 10.0f);
            t.z = 20.0f;
            particle_add(D_006C98E8, &p, &t, 0.0f);
        }
    }
}
