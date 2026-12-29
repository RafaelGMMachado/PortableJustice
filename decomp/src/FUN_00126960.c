/* FUN_00126960: atualizacao de um projetil que cai (hipotese: meteoro); no
 * impacto solta destrocos e particulas, depois encolhe e se destroi. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Self {
    char p0[8];
    VEnt *vt;            /* 0x08 */
    char pC[0x34];
    V3 pos;              /* 0x40 */
    f32 vz;              /* 0x4C */
    f32 scale;           /* 0x50 */
    s32 t;               /* 0x54 */
    s32 delay;           /* 0x58 */
    s32 hit;             /* 0x5C */
} Self;

typedef struct Debris {
    char p0[0x134];
    s32 flags;           /* 0x134 */
    char p138[0x4C];
    s32 once;            /* 0x184 */
} Debris;

extern struct { u32 seed; } D_003F7278;
extern struct { void *world; } D_003F7368;
extern char D_004D4AD0[];
extern char D_003CAC30[];
extern char D_003CAC60[];
extern char D_003CAC78[];
extern char D_003CAC90[];

extern void FUN_00126fd8(Self *, s32, f32, f32, f32);
extern f32 FUN_001b5610(void *, V3 *, f32);
extern s32 FUN_001819b8(void);
extern s32 FUN_001819c0(void);
extern s32 lib_fixunssfsi(f32);
extern void *FUN_0017b380(s32);
extern Debris *LooseIceChunk_construct(void *, V3 *, s32);
extern void FUN_0029e7b0(Debris *, s32);
extern void FUN_0029d0b8(Debris *, s32);
extern void FUN_0029d108(Debris *, s32);
extern f32 FUN_00142c98(u16);
extern f32 FUN_00142d50(u16);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(s32, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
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

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline f32 lerp(f32 a, f32 b, f32 t)
{
    return t * (b - a) + a;
}

static inline void destroy(Self *self)
{
    if (self) {
        VEnt *e = &self->vt[21];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, 3);
    }
}

s32 EffectDropIceChunk_v2(Self *self)
{
    V3 p;
    V3 w;
    V3 n;
    V3 t;
    s32 i;
    s32 j;

    if (--self->delay > 0)
        return 0;
    self->t++;
    if (self->hit) {
        if (self->t < 294) {
            f32 f = (f32)self->t / 6.0f;

            if (f > 1.0f) {
                f = 1.0f;
                FUN_00126fd8(self, -1, 12.0f, 0.0f, 0.0f);
            } else {
                FUN_00126fd8(self, 0x40000020, 18.0f, 125.0f, 150.0f);
            }
            self->scale = lerp(0.0f, 1.5f, f);
        }
        if (self->t >= 294) {
            f32 g = (f32)(self->t - 294) / 6.0f;

            if (g > 1.0f)
                g = 1.0f;
            self->scale = lerp(1.5f, 0.0f, g);
        }
        {
        s32 last = 300;

        if (self->t > last) {
            destroy(self);
            return 0;
        }
        }
    } else {
        self->pos.z -= self->vz;
        p = self->pos;
        if (self->pos.z <= FUN_001b5610(D_003F7368.world, &p, 12.0f)) {
            s32 cur = FUN_001819b8();

            if ((f32)cur / ((f32)FUN_001819c0() - 1.0f) < 0.9f) {
                for (i = 0; i < 5; i++) {
                    V3 *d = &t;
                    s32 kind;

                    randdir(&t);
                    { f32 s = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z); v3_scale(d, s); }
                    n = *d;
                    v3_mul(&w, &n, 20.0f);
                    v3_add(&p, &self->pos, &w);
                    kind = rnd() % 10 + 5;
                    {
                        Debris *o = LooseIceChunk_construct(FUN_0017b380(0x248), &p, kind);

                        FUN_0029e7b0(o, 0x28050);
                        FUN_0029d0b8(o, 0);
                        FUN_0029d108(o, 60);
                        o->once = 1;
                        o->flags |= 0x400;
                    }
                }
            }
            p = self->pos;
            p.z += 12.0f;
            for (j = 0; j < 50; j++) {
                u16 a = rnd() % 0xFFFE;
                f32 c = FUN_00142c98(a);

                v3_set(&w, c, FUN_00142d50(a), 0.0f);
                v3_set(&n, w.x * 35.0f, w.y * 35.0f, w.z);
                particle_add(D_004D4AD0, &p, &n, 0.0f);
            }
            FUN_00126fd8(self, 0x8000020, 24.0f, 100.0f, 100.0f);
            {
                s32 snd = 0;

                u16 k = rnd() % 3;

                if (k == 0)
                    snd = lump_get_entry(D_003CAC30, D_003CAC60, 1);
                else if (k == 1)
                    snd = lump_get_entry(D_003CAC30, D_003CAC78, 1);
                else if (k == 2)
                    snd = lump_get_entry(D_003CAC30, D_003CAC90, 1);
                w = self->pos;
                FUN_001a4640(snd, &w, 1.0f);
            }
            destroy(self);
            return 0;
        }
    }
    return 1;
}
