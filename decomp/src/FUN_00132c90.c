#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Self {
    s32 f0;
    char ref[4];        /* 0x04 */
    VE *vt;             /* 0x08 */
    s32 flags;          /* 0x0C */
} Self;

typedef struct Ator {
    char p0[0x3DC];
    s32 f3DC;           /* 0x3DC */
    char p3E0[0x1DC];
    s32 f5BC;           /* 0x5BC */
    char p5C0[0x1C4];
    s32 f784;           /* 0x784 */
    s32 f788;           /* 0x788 */
    s32 f78C;           /* 0x78C */
} Ator;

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

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline s32 difere(s32 x, s32 y)
{
    return x ^ y;
}

static inline s32 ocupado(Ator *a)
{
    return difere(a->f784, 8) && difere(a->f78C, 8) && difere(a->f788, 8) && (difere(a->f784, 6) || difere(a->f5BC, 2));
}

s32 EffectZatannaFly_v2(Self *self)
{
    Ator *ator = handle_target(self->ref);
    V3 pos;
    V3 a;
    V3 b;
    V3 t;
    V3 c;
    V3 d;
    V3 *p;
    s32 i;

    if (!(self->flags & 1) || (!ator->f3DC && ocupado(ator))) {
        if (self)
            ((DtorFn)self->vt[21].f)((char *)self + self->vt[21].d, 3);
        return 0;
    }
    for (i = 0; i < 4; i++) {
        f32 speed = frand() * 3.0f + 2.0f;
        void *part = i & 1 ? D_004D51B0 : D_004D5208;

        randdir(&t);
        p = &t;
        v3_scale(p, invsqrt(t.x * t.x + t.y * t.y + t.z * t.z));
        b = *p;
        v3_mul(&a, &b, speed);
        t = FUN_001894d0(handle_target(self->ref), 2);
        v3_add(&pos, &a, &t);
        particle_add(part, &pos, &D_004D5838, 0.0f);

        randdir(&d);
        p = &d;
        v3_scale(p, invsqrt(d.x * d.x + d.y * d.y + d.z * d.z));
        c = *p;
        v3_mul(&b, &c, speed);
        d = FUN_001894d0(handle_target(self->ref), 3);
        v3_add(&a, &b, &d);
        pos = a;
        particle_add(part, &pos, &D_004D5838, 0.0f);
    }
    return 1;
}
