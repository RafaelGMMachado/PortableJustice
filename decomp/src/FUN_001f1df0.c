/* FUN_001f1df0 (EffectTimestop): 20 particulas sorteadas dentro da esfera, puxadas para o centro.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char anim[0x2C0];       /* 0x0A8 */
    s32 player;             /* 0x368 */
    char p36C[0x38C];
    char powers[0x8C];      /* 0x6F8 */
    s32 action;             /* 0x784 */
} Actor;

/* EffectTimestop (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 state;              /* 0x0C */
    V3 pos;                 /* 0x10 */
    f32 radius;             /* 0x1C */
    f32 maxRadius;          /* 0x20 */
    s32 height;             /* 0x24 */
    s32 power;              /* 0x28 */
    s32 timer;              /* 0x2C */
    s32 end;                /* 0x30 */
    s32 duration;           /* 0x34 */
    s32 sound;              /* 0x38 */
    f32 f3C;                /* 0x3C */
    char p40[0x18];
    Handle target[32];      /* 0x58 */
    Actor *o;               /* 0xD8 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern struct { u32 v; } D_003F7278; /* semente do gerador (objeto no C++) */

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

extern V3 D_004D5838;
extern void FUN_001f1df0(Self *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern char D_006C41C8[];
extern s32 lib_fixunssfsi(f32);
static inline f32 frand(void) { return (f32)(s32)rnd() * 0.000015258789f; }

/* sorteia um vetor na esfera unitaria */
static inline void randvec(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    do {
        v->x = 2.0f * frand() - 1.0f;
        v->y = 2.0f * frand() - 1.0f;
        v->z = 2.0f * frand() - 1.0f;
    } while (v->x * v->x + v->y * v->y + v->z * v->z > 1.0f);
}

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }

static inline void v3_norm(V3 *v)
{
    f32 k = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, k);
}

void FUN_001f1df0(Self *self)
{
    V3 p, v, t, r, d;
    s32 i;

    for (i = 0; i < 20; i++) {
        randvec(&r);
        t = r;
        v3_mul(&v, &t, self->radius);
        v3_add(&p, &self->pos, &v);
        p.z = self->pos.z;
        v3_sub(&d, &self->pos, &p);
        v3_norm(&d);
        t = d;
        v3_mul(&v, &t, 25.0f);
        particle_add(D_006C41C8, &p, &v, 0.0f);
        particle_add(D_006C41C8, &p, &D_004D5838, 0.0f);
    }
}
