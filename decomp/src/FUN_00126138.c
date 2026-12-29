/* FUN_00126138: construtor de um objeto animado com som; o modo 'flag' solta quatro faiscas.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Fx {
    char p0[0x134];
    s32 flags;
    char p138[0x4C];
    s32 f184;
} Fx;

typedef struct Anim { char p0[0x30]; } Anim;

typedef struct Self {
    char p0[8];
    char *vt;               /* 0x08 */
    char pC[4];
    Anim anim;              /* 0x10 */
    V3 pos;                 /* 0x40 */
    f32 f4C;
    f32 speed;              /* 0x50 */
    s32 f54;
    s32 f58;
    s32 flag;               /* 0x5C */
} Self;

extern char D_003B4C48[];
extern char D_003CABE8[], D_003CABF8[], D_003CAC08[], D_003CAC18[];
extern char D_003CAC30[], D_003CAC40[], D_003CAC50[], D_003CAC60[], D_003CAC78[], D_003CAC90[];
extern struct Rng { u32 s; } D_003F7278;
extern s32 D_003F7368;
__asm__(".extern D_003F7368, 16");
extern f32 D_006BC8F8[ ];

extern void Effect_construct(Self *, char *);
extern void StandardModel_construct_002bf378(Anim *);
extern void *lump_get_entry(char *, char *, s32);
extern void StandardModel_v3(Anim *, void *);
extern void StandardModel_v5(Anim *, void *);
#ifdef __mips__
extern void StandardModel_v7(Anim *, s64);
#else
extern void StandardModel_v7(Anim *, s64);
#endif
extern unsigned char StandardModel_v14(Anim *);
extern void StandardModel_v15(Anim *, s32);
extern void StandardModel_v17(Anim *, f32);
extern void StandardModel_v19(Anim *, f32);
extern s32 FUN_001819b8(void);
extern s32 FUN_001819c0(void);
extern s32 lib_fixunssfsi(f32);
extern void *FUN_0017b380(u32);
extern Fx *LooseIceChunk_construct(void *, V3 *, s32);
extern void FUN_0029e7b0(Fx *, s32);
extern void FUN_0029d0b8(Fx *, s32);
extern void FUN_0029d108(Fx *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern f32 FUN_001b5610(s32, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *out = *v;
}

static inline void modo(Anim *a, s32 k) { StandardModel_v7(a, k); }
static inline void modo64(Anim *a, s64 k) { StandardModel_v7(a, k); }
static inline void modo2(Anim *a, s32 k) { StandardModel_v7(a, 1 << k); }
static inline void dirnorm(V3 *out, V3 *r) { randdir(r); v3_norm(out, r); }
static inline V3 *v3_n(V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v->x *= s; v->y *= s; v->z *= s; return v; }
static inline V3 *rd_p(V3 *r) { randdir(r); return r; }
static inline V3 rd_v(void) { V3 r; randdir(&r); return r; }
static inline V3 rd_w(void) { V3 r; r.x = 2.0f * frand() - 1.0f; r.y = 2.0f * frand() - 1.0f; r.z = 2.0f * frand() - 1.0f; return r; }
static inline void v3_norm3(V3 *out, V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v3_set(v, v->x * s, v->y * s, v->z * s); *out = *v; }
static inline V3 v3_normv(V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v->x *= s; v->y *= s; v->z *= s; return *v; }
static inline V3 *v3_n2(V3 *v) { f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z); v->x *= s; v->y *= s; v->z *= s; return v; }
static inline void rv(V3 *out) { V3 r; randdir(&r); v3_norm(out, &r); }
static inline V3 rvv(void) { V3 r; randdir(&r); return v3_normv(&r); }
static inline V3 rvw(void) { V3 r; randdir(&r); return *v3_n2(&r); }

#define DIRETO r.x = 2.0f * frand() - 1.0f; r.y = 2.0f * frand() - 1.0f; r.z = 2.0f * frand() - 1.0f;
static inline f32 len2(V3 *v) { return v->x * v->x + v->y * v->y + v->z * v->z; }
static inline V3 *escala(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; return v; }
#define ESC q->x *= k; q->y *= k; q->z *= k; t = *q;
Self *EffectDropIceChunk_construct(Self *self, char *actor, s32 a2, V3 *pos, s32 flag, f32 f)
{
    V3 p;

    Effect_construct(self, actor);
    self->vt = D_003B4C48;
    StandardModel_construct_002bf378(&self->anim);
    self->pos = *pos;
    self->f4C = f;
    self->f58 = a2;
    self->f54 = 0;
    self->flag = flag;
    if (flag) {
        V3 o;  V3 t;  V3 r;
        s32 a, b;
        s32 i;

        StandardModel_v3(&self->anim, lump_get_entry(D_003CABE8, D_003CABF8, 1));
        StandardModel_v5(&self->anim, lump_get_entry(D_003CABE8, D_003CAC08, 1));
        StandardModel_v7(&self->anim, 1 << (rnd() % 3));
        self->speed = 0;
        a = FUN_001819b8();
        b = FUN_001819c0();
        if ((f32)a / ((f32)b - 1.0f) < 0.9f) {
            for (i = 3; i >= 0; i--) {
                Fx *fx;
                s32 n;

                { V3 *q = &r; f32 k; randdir(&r); k = invsqrt(r.x * r.x + r.y * r.y + r.z * r.z); ESC }

                v3_mul(&o, &t, 5.0f);
                v3_add(&p, &self->pos, &o);
                n = (rnd() & 1) + 1;
                fx = LooseIceChunk_construct(FUN_0017b380(0x248), &p, n);
                FUN_0029e7b0(fx, 0x28048);
                FUN_0029d0b8(fx, 0);
                FUN_0029d108(fx, 0x3C);
                fx->f184 = 1;
                fx->flags |= 0x400;
            }
        }
        {
            void *snd = lump_get_entry(D_003CABE8, D_003CAC18, 1);

            p = self->pos;
            FUN_001a4640(snd, &p, 1.0f);
        }
    } else {
        void *snd;

        StandardModel_v3(&self->anim, lump_get_entry(D_003CAC30, D_003CAC40, 1));
        StandardModel_v5(&self->anim, lump_get_entry(D_003CAC30, D_003CAC50, 1));
        StandardModel_v19(&self->anim, self->speed);
        StandardModel_v15(&self->anim, (StandardModel_v14(&self->anim) | 2) & 0xFF);
        p = self->pos;
        StandardModel_v17(&self->anim, FUN_001b5610(D_003F7368, &p, 12.0f) + 6.0f);
        self->pos.z = D_006BC8F8[0] + 20.0f;
        self->speed = frand() * 0.5f + 2.0f;
        {
            u16 k = rnd() % 3;

            snd = 0;
            if (k == 0)
                snd = lump_get_entry(D_003CAC30, D_003CAC60, 1);
            else if (k == 1)
                snd = lump_get_entry(D_003CAC30, D_003CAC78, 1);
            else if (k == 2)
                snd = lump_get_entry(D_003CAC30, D_003CAC90, 1);
        }
        p = self->pos;
        FUN_001a4640(snd, &p, 1.0f);
    }
    return self;
}
