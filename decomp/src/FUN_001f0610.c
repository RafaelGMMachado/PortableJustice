#include "../include/function_names.h"
#include "../include/common.h"

/* Power::EffectHeal::Update: devolve vida, gira os aneis de luz e move o brilho com o dono. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Vt { V3 v; s32 pad; } Vt;     /* vaga de 16 bytes */
typedef struct Sub { s32 on; s32 id; char mat[0x30]; } Sub;

typedef struct Emit { char p0[0x58]; char node[0x30]; V3 pos; } Emit;
typedef struct Heal {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    f32 rate;       /* 0x0C */
    s32 end;        /* 0x10 */
    Sub sub;        /* 0x14 */
    V3 pt[3];       /* 0x4C */
    u8 alpha;       /* 0x70 */
    s32 ring[13];   /* 0x74 */
    f32 rise;       /* 0xA8 */
    s32 level;      /* 0xAC */
    s32 fB0;        /* 0xB0 */
    s32 fB4;        /* 0xB4 */
    H emit;         /* 0xB8 */
    H hBC;          /* 0xBC */
} Heal;

extern s32 D_003F736C;
extern u32 D_003F7278;
extern char D_006C3F60[];
extern char D_006C3FB8[];
extern char D_006C4010[];
extern char D_003D9B18[];
extern char D_003D9B28[];
extern V3 D_004D5838;
extern void handle_set(H *, void *);
extern s64 actor_get_flags(void *);
extern s32 FUN_0018ac88(void);
extern s32 FUN_0018af88(s32);
extern void FUN_0018ad50(s32);
extern void FUN_0018adc8(s32, void *);
extern void FUN_0018ad88(s32);
extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern void *FUN_0017b380(s32);
extern void *GlowingShaft_construct(void *, V3 *, s32, s32, s32, s32, s32, char *, s32, char *, s32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 lib_cosf(f32);
extern f32 lib_sinf(f32);
extern s32 lib_fixunssfsi(f32);

static inline void v3_mul(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt_(f32 x)
{
    union { f32 f; u32 i; } u;

    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline f32 frnd(void) { return (f32)(s32)rnd() * (1.0f / 65536.0f); }
static inline f32 rnd1(void) { return frnd() * 2.0f - 1.0f; }
static inline V3 *rand_dir(V3 *v)
{
    V3 *w = v;

    v3_set(v, rnd1(), rnd1(), rnd1());
    v3_mul(w, rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z));
    return w;
}
#define SUB_POSE(m, p, d, a, b) (a = *(p), b = *(d), FUN_00143180(m, &a, &b, 1.0f))
static inline void sub_bind(Sub *s)
{
    if (!FUN_0018af88(s->id)) {
        s->id = FUN_0018ac88();
        s->on = 1;
    }
    FUN_0018ad50(s->id);
    FUN_0018adc8(s->id, s->mat);
}
static inline void rot2(f32 *x, f32 *y, f32 c, f32 s)
{
    f32 o = *x;

    *x = *x * c + *y * s;
    *y = -o * s + *y * c;
}
static inline s32 h_ok(H *h) { return h->p != 0; }
static inline void glow_move(Heal *self)
{
    if (h_ok(&self->hBC)) {
        char *o = handle_target(&self->hBC);
        VE *e = VENT(o, 0x10);
        char *t = o + e->d;

        ((void (*)(void *, V3 *))e->f)(t, POS(handle_target(&self->h)));
    }
}
#define GLOW_NEW(self, pos) \
    { \
        void *mem; \
        self->fB0 = 1; \
        mem = FUN_0017b380(0x70); \
        pos = *POS(FUN_0025a298(&self->h)); \
        FUN_0025a200(&self->hBC, FUN_00158e40(mem, &pos, self->end - D_003F736C + 10, 205, 149, 12, 200, \
            D_003D9B18, self->fB4, D_003D9B28, 0)); \
    }

static inline f32 *elem(f32 *p, s32 i) { return (f32 *)((char *)p + i * 12); }

s32 Power_EffectHeal_v2(Heal *self)
{
    union {
        struct { Vt up, a, b; } x;
        struct { Vt v, d, r, a, b; } y;
        V3 pos;
    } u;

    if (D_003F736C >= self->end) {
        Sub *sub = &self->sub;
        s32 dead = 1;

        if (FUN_0018af88(sub->id)) {
            V3 *p = POS(handle_target(&self->h));

            dead = 0;
            v3_set(&u.x.up.v, 0.0f, 1.0f, 0.0f);
            SUB_POSE(self->sub.mat, p, &u.x.up.v, u.x.a.v, u.x.b.v);
            sub_bind(sub);
            FUN_0018ad88(sub->id);
        }
        if (dead) {
            DESTROY(self);
        }
        return 1;
    }
    if (actor_get_flags(handle_target(&self->h)) & 0x800000) {
        DESTROY(self);
        return 0;
    }
    {
        f32 hp = VC(f32, VC(void *, handle_target(&self->h), 0x148), 0x58);

        VC1(void, VC(void *, handle_target(&self->h), 0x148), 0x50, f32, hp + self->rate);
    }
    if (!(actor_get_flags(handle_target(&self->h)) & 0x100000)) {
        if (self->level == 5 && !self->fB0)
            GLOW_NEW(self, u.pos);
        glow_move(self);
        return 1;
    } else {
        if (self->level >= 2) {
            Sub *sub = &self->sub;
            f32 ang = 0.15707964f;
            f32 c, s;
            s32 i, n;
            V3 *p = POS(handle_target(&self->h));

            v3_set(&u.y.v.v, 0.0f, 1.0f, 0.0f);
            SUB_POSE(self->sub.mat, p, &u.y.v.v, u.y.a.v, u.y.b.v);
            c = lib_cosf(ang);
            s = lib_sinf(ang);
            sub_bind(sub);
            n = 1;
            if (self->level >= 3) n = 2;
            if (self->level >= 5) n++;
            for (i = 0; i < n; i++) {
                rot2(elem(&self->pt[0].x, i), elem(&self->pt[0].y, i), c, s);
                if (self->end - D_003F736C < 20) {
                    *elem(&self->pt[0].x, i) *= 0.93f;
                    *elem(&self->pt[0].y, i) *= 0.93f;
                }
                *elem(&self->pt[0].z, i) += self->rise;
                particle_add(D_006C3F60, &self->pt[i], &D_004D5838, 0.0f);
            }
            if (self->level >= 4) {
                s32 m, j;

                v3_set(&u.y.v.v, 0.0f, 0.0f, 0.0f);
                for (m = 0; m < n; m++) {
                    for (j = 0; j < 25; j++) {
                        u.y.v.v.z = self->pt[m].z;
                        u.y.d.v = *rand_dir(&u.y.r.v);
                        u.y.d.v.z = 0.0f;
                        v3_mul(&u.y.d.v, rsqrt_(u.y.d.v.x * u.y.d.v.x + u.y.d.v.y * u.y.d.v.y + u.y.d.v.z * u.y.d.v.z));
                        u.y.r.v = u.y.d.v;
                        v3_mul(&u.y.d.v, 25.0f);
                        particle_add((j & 3) ? D_006C4010 : D_006C3FB8, &u.y.v.v, &u.y.d.v, 0.0f);
                    }
                }
            }
            FUN_0018ad88(sub->id);
        }
        if (!self->fB0)
            GLOW_NEW(self, u.pos);
        glow_move(self);
    }
    return 1;
}
