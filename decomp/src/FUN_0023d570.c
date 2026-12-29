/* FUN_0023d570 (SpellWhirlpool): no quadro do disparo, lança o redemoinho para a frente com a duração do nível; até lá,
   gira cada vez mais gotas em volta da mão. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **bank;            /* 0x260 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x308];
    Info info;              /* 0x308 */
} Def;

/* jato de água: efeito ligado a uma matriz */
typedef struct Bolt {
    s32 own;                /* 0x00 */
    void *fx;               /* 0x04 */
    char seg[0x30];         /* 0x08 */
} Bolt;

typedef struct Params { f32 speed; f32 spread; f32 dmg; } Params;

typedef struct Weapon {
    s32 f00;
    Params *params;         /* 0x04 */
    s32 flags;              /* 0x08 */
    char p0C[8];
    s32 f14;                /* 0x14 */
    s32 f18;                /* 0x18 */
} Weapon;

typedef struct Shot {
    VE *vt;                 /* 0x00 */
    char p04[0x54];
    Weapon *weapon;         /* 0x58 */
} Shot;

/* SpellWhirlpool (nome do RTTI) */
typedef struct Whirlpool {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    Bolt bolt;              /* 0x3C */
    s32 count;              /* 0x74 */
    void *anim;             /* 0x78 */
} Whirlpool;

typedef struct Forced { s32 n; } Forced;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFR)(V3 *, void *);
typedef void (*PFVP)(void *, void *, V3 *);

extern char D_006C67A0[];
extern char D_003DF8B8[];
extern char D_003D8ED0[];
extern char D_003D8EA0[];

extern s32 D_003F736C;
extern struct { u32 seed; } D_003F7278;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003F8970[];

extern void FUN_001894d0(V3 *, Actor *, s32);
extern void FUN_00143180(void *, V3 *, V3 *, f32);
extern s32 FUN_0018af88(void *);
extern void *FUN_0018ac88(void);
extern void FUN_0018ad50(void *);
extern void FUN_0018adc8(void *, void *);
extern void FUN_0018ad88(void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(s32);
extern Shot *ActorProjectile_construct_0027bd50(void *, Actor *, V3 *, V3 *, s32, char *);
extern f32 FUN_0019f790(Whirlpool *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }
static inline f32 m_80(void *o) { VE *e = VENT(o, 0x80); return ((PFF)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }
static inline void *s_body(void *o) { VE *e = VENT(o, 0x118); return ((PFP)e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_norm(V3 *r, V3 *v)
{
    v3_scale(v, rsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *r = *v;
}

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Whirlpool *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* valor do poder no nível atual */
static inline f32 stat(Whirlpool *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
}

/* sorteio do próprio objeto (LCG), 0 a 1 */
static inline u32 rnd(Whirlpool *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}
static inline f32 rndf(Whirlpool *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

/* sorteio global */
static inline u32 grnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 grnd1(void) { return (f32)(s32)grnd() * 0.0000152587890625f * 2.0f - 1.0f; }

static inline void rand_dir(V3 *out, V3 *r)
{
    V3 *v = r;

    v3_set(r, grnd1(), grnd1(), grnd1());
    v3_scale(v, rsqrt(r->x * r->x + r->y * r->y + r->z * r->z));
    *out = *v;
}

static inline void link(void *m, V3 *pos, V3 *dir) { FUN_00143180(m, pos, dir, 1.0f); }

void FUN_0023d570(Whirlpool *self)
{
    V3 tip;
    V3 acc;
    V3 vel;
    V3 pos;
    V3 dir;
    V3 up;
    V3 r;
    s32 i;

    if (self->ev) {
        Bolt *b;

        if (!FUN_00108860(self->o->pool, self->anim, self->ev, 1)) {
            Shot *shot;
            Weapon *w;

            self->ev = 0;
            FUN_001894d0(&tip, self->o, 0);
            tip.z = m_80(o_138(self->o)) + 13.0f;
            {
                Actor *o = self->o;

                v3_set(&acc, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
            }
            shot = ActorProjectile_construct_0027bd50(FUN_0017b380(0xD0), self->o, &tip, &acc, 0x34, D_003DF8B8);
            w = shot->weapon;
            {
                Params *m = w->params;

                m->dmg = FUN_0019f790(self);
            }
            {
                Params *m = w->params;

                m->speed = stat(self, D_003F8970);
            }
            {
                void *body = s_body(shot);
                V3 *pt = &pos;
                VE *e = VENT(body, 0x30);
                char *t = (char *)body + e->d;
                void *src = s_body(shot);
                VE *g = VENT(src, 0x28);

                ((PFR)g->f)(pt, (char *)src + g->d);
                v3_mul(&vel, &pos, w->params->speed);
                ((PFVP)e->f)(t, shot, &vel);
            }
            w->f18 = (s32)(stat(self, D_003D8ED0) * 60.0f);
            w->f14 = (s32)(stat(self, D_003D8EA0) * 60.0f);
            self->state = 1;
        }
        FUN_001894d0(&tip, self->o, 0);
        b = &self->bolt;
        v3_set(&acc, 0.0f, 1.0f, 0.0f);
        dir = tip;
        up = acc;
        link(b->seg, &dir, &up);
        if (!FUN_0018af88(b->fx)) {
            b->fx = FUN_0018ac88();
            self->bolt.own = 1;
        }
        FUN_0018ad50(b->fx);
        FUN_0018adc8(b->fx, b->seg);
        v3_set(&acc, 0.0f, 0.0f, 0.0f);
        v3_set(&vel, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < self->count; i++) {
            f32 k = rndf(self) * 48.0f + -24.0f;

            rand_dir(&dir, &r);
            v3_mul(&pos, &dir, k);
            vel = pos;
            v3_neg(&pos, &vel);
            acc = pos;
            particle_add(D_006C67A0, &acc, &vel, 0.0f);
        }
        FUN_0018ad88(b->fx);
        self->count += 6;
    }
}
