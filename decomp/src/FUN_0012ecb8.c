/* FUN_0012ecb8: emissor que solta `count` partículas por quadro em direções aleatórias a partir de
 * um osso do ator, enquanto durar. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Self {
    s32 f0;
    char ref[4];        /* 0x04 */
    VE *vt;             /* 0x08 */
    s32 bone;           /* 0x0C */
    s32 life;           /* 0x10 */
    s32 forever;        /* 0x14 */
    f32 speed;          /* 0x18 */
    f32 range;          /* 0x1C */
    s32 count;          /* 0x20 */
} Self;

typedef void (*DtorFn)(void *, s32);

extern u32 D_003F7278;
extern char D_004D51B0[];
extern char D_004D5208[];
extern V3 D_004D5838;

extern V3 FUN_001894d0(void *, s32);
extern void *handle_target(void *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline f32 frange(f32 *a, f32 *b) { f32 r = frand(); return *a + r * *b; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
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

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_norm(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

s32 EffectSparkles_v2(Self *self)
{
    V3 pos;
    V3 vel;
    V3 dir;
    V3 t;
    s32 i;
    V3 *p;

    if (!self->forever && --self->life < 0) {
        if (self)
            ((DtorFn)self->vt[21].f)((char *)self + self->vt[21].d, 3);
        return 0;
    }
    for (i = 0; i < self->count; i++) {
        f32 speed = frange(&self->speed, &self->range);

        randdir(&t);
        p = &t;
        v3_scale(p, invsqrt(t.x * t.x + t.y * t.y + t.z * t.z));
        dir = *p;
        v3_mul(&vel, &dir, speed);
        t = FUN_001894d0(handle_target(self->ref), self->bone);
        v3_add(&pos, &vel, &t);
        particle_add(i & 1 ? D_004D51B0 : D_004D5208, &pos, &D_004D5838, 0.0f);
    }
    return 1;
}
