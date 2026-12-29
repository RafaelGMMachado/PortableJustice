/* FUN_0013e160: enquanto o dono continuar ativo, solta duas rajadas de 4 faiscas em direcoes
 * aleatorias, uma em cada ponto de apoio (0 e 1) do ator. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct VObj {
    VE *vt;
} VObj;

typedef struct Self {
    s32 f0;
    char ref[4];        /* 0x04 */
    VE *vt;             /* 0x08 */
} Self;

typedef void (*DtorFn)(void *, s32);

extern u32 D_003F7278;
extern char D_004D51B0[];
extern char D_004D5208[];
extern V3 D_004D5838;

extern V3 FUN_001894d0(void *, s32);
extern VObj *handle_target(void *);
extern u32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

#define VCALL(o, n, type) ((type)(o)->vt[n].f)
#define VSELF(o, n) ((void *)((char *)(o) + (o)->vt[n].d))

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline f32 frange(f32 a, f32 b)
{
    return a + frand() * b;
}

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
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi((f32)c.u * -0.5f + 1.5973587e9f);
    return c.f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline s32 is_active(VObj *o)
{
    VObj *s = VCALL(o, 37, VObj *(*)(void *))(VSELF(o, 37));

    return VCALL(s, 7, s32 (*)(void *))(VSELF(s, 7));
}

s32 EffectZatannaLift_v2(Self *self)
{
    V3 center;
    V3 pos;
    V3 vel;
    V3 t;
    V3 dirA;
    V3 dirB;
    s32 i;
    s32 j;

    if (!is_active(handle_target(self->ref))) {
        if (self)
            VCALL(self, 21, DtorFn)(VSELF(self, 21), 3);
        return 0;
    }
    center = FUN_001894d0(handle_target(self->ref), 0);
    for (i = 0; i < 4; i++) {
        f32 speed = frange(2.0f, 3.0f);
        V3 *p;

        randdir(&dirA);
        p = &dirA;
        v3_scale(p, invsqrt(dirA.x * dirA.x + dirA.y * dirA.y + dirA.z * dirA.z));
        t = *p;
        v3_mul(&vel, &t, speed);
        v3_add(&pos, &vel, &center);
        particle_add(i & 1 ? D_004D51B0 : D_004D5208, &pos, &D_004D5838, 0.0f);
    }
    pos = FUN_001894d0(handle_target(self->ref), 1);
    center = pos;
    for (j = 0; j < 4; j++) {
        f32 speed = frange(2.0f, 3.0f);
        V3 *p;

        randdir(&dirB);
        p = &dirB;
        v3_scale(p, invsqrt(dirB.x * dirB.x + dirB.y * dirB.y + dirB.z * dirB.z));
        t = *p;
        v3_mul(&vel, &t, speed);
        v3_add(&pos, &vel, &center);
        particle_add(j & 1 ? D_004D51B0 : D_004D5208, &pos, &D_004D5838, 0.0f);
    }
    return 1;
}
