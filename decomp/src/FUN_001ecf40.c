/* FUN_001ecf40 (EffectGLHammer): construtor: carrega os modelos, le os valores do poder na tabela, sorteia os bonus e
   calcula a posicao do martelo e do alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Info {
    char p00[0x48];
    u8 kind;                /* 0x48 */
    char p49[7];
    f32 bonus;              /* 0x50 */
} Info;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0x25A];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Actor;

typedef struct Mat34 { f32 v[9]; V3 pos; } Mat34;

/* EffectGLHammer (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x004 */
    char *vt;               /* 0x008 */
    Actor *hero;            /* 0x00C */
    s32 level;              /* 0x010 */
    void *obj;              /* 0x014 */
    void *tex;              /* 0x018 */
    V3 pos;                 /* 0x01C */
    V3 off;                 /* 0x028 */
    V3 dir;                 /* 0x034 */
    V3 axis;                /* 0x040 */
    V3 fwd;                 /* 0x04C */
    Mat34 mtx;              /* 0x058 */
    f32 ground;             /* 0x088 */
    s32 f8C;
    char trail[0x58];       /* 0x090 */
    char emitter[0x30];     /* 0x0E8 */
    V3 emitPos;             /* 0x118 */
    char p124[0x34];
    s32 state;              /* 0x158 */
    f32 ang;                /* 0x15C */
    f32 speed;              /* 0x160 */
    f32 scale;              /* 0x164 */
    f32 base;               /* 0x168 */
    f32 damage;             /* 0x16C */
    f32 f170;               /* 0x170 */
    f32 radius;             /* 0x174 */
    f32 len;                /* 0x178 */
    V3 org;                 /* 0x17C */
    V3 f188;                /* 0x188 */
    s32 f194;               /* 0x194 */
    s32 ticks;              /* 0x198 */
    s32 grow;               /* 0x19C */
    void *markTex;          /* 0x1A0 */
    void *markObj;          /* 0x1A4 */
    V3 mark;                /* 0x1A8 */
    s32 alpha;              /* 0x1B4 */
    s32 push;               /* 0x1B8 */
    s32 stun;               /* 0x1BC */
    f32 force;              /* 0x1C0 */
} Self;

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

/* chamadas virtuais do ator */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }

static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
extern struct { u32 v; } D_003F7278; /* semente do gerador (objeto no C++) */

static inline u32 rnd(void)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return D_003F7278.v >> 16;
}

extern char D_003F8980[];
extern char *D_003A9DE8[];
extern Self *Effect_construct(Self *, Actor *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
static inline f32 frand(void) { return (f32)(s32)rnd() * 0.000015258789f; }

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

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
typedef struct Hero { char p00[4]; s8 level; char p05[0xB3]; } Hero;
extern Hero D_006C2D60[];
extern void *D_003F7368;
extern char D_003B86C0[];
extern char D_003D99D8[];
extern char D_003D99E8[];
extern char D_003D99F8[];
extern char D_003D9A08[];
extern char D_003D8E90[];
extern char D_003F89B8[];
extern char D_003F8990[];
extern char D_003F8978[];
extern char D_003F89A0[];
extern char D_003F89A8[];
extern void *lib_memset(void *, s32, s32);
extern f32 FUN_001b5610(void *, V3 *, f32);
extern void FUN_00259510(Actor *, Mat34 *);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

static inline V3 v3_normalize(V3 *v)
{
    v3_norm(v);
    return *v;
}

#define PART(n) FUN_00176f38(self->hero->names[0], n, 1)
#define VALUE(n) FUN_001ac028(0, info->kind, info, n, D_003A9DE8[(u8)level])

static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

static inline s32 hero_level(Hero *t, s32 n) { return t[n].level; }

Self *Power_EffectGLHammer_construct(Self *self, Actor *hero, s32 level, Info *info, f32 len)
{
    V3 a, b, c, d, e, f;

    Effect_construct(self, hero);
    self->level = level;
    self->hero = hero;
    self->vt = D_003B86C0;
    v3_zero(&self->pos);
    v3_zero(&self->off);
    v3_zero(&self->dir);
    v3_zero(&self->axis);
    v3_zero(&self->fwd);
    lib_memset(&self->mtx, 0, 0x30);
    {
        V3 *p = POS(hero);

        v3_set(&b, 0.0f, 0.0f, vflt(hero, 0x38));
        { f32 x = p->x + b.x, y = p->y + b.y, z = p->z + b.z; a.x = x; a.y = y; a.z = z; }
    }
    LightEffect_construct(self->trail, &a, 0, 0, 0.0f, 128.0f, 0.0f, 96.0f, 0.0f, 128.0f, 0.0f, 96.0f, 180.0f, 180.0f, 0.6f,
                 10000.0f);
    v3_set(&self->org, 0.0f, 0.0f, 0.0f);
    v3_set(&self->f188, 0.0f, 0.0f, 0.0f);
    v3_set(&self->mark, 0.0f, 0.0f, 0.0f);
    self->tex = PART(D_003D99D8);
    self->obj = PART(D_003D99E8);
    self->markObj = PART(D_003D99F8);
    self->markTex = PART(D_003D9A08);
    self->scale = VALUE(D_003F89B8);
    self->base = VALUE(D_003F8990);
    self->damage = self->base = self->base + self->base * ((hero_level(D_006C2D60, hero->player) - 1) * info->bonus);
    self->f170 = VALUE(D_003F8978) * 12.0f;
    self->radius = VALUE(D_003F8980) * 12.0f;
    FUN_00259510(self->hero, &self->mtx);
    self->mtx.pos.x = 0.0f;
    self->mtx.pos.y = 0.0f;
    self->mtx.pos.z = 0.0f;
    self->push = 0;
    self->stun = 0;
    if (frand() < VALUE(D_003D8E90)) {
        self->push = 1;
        self->force = VALUE(D_003F89A0) * 100.0f;
    }
    if (frand() < VALUE(D_003F89A8))
        self->stun = 1;
    v3_set(&d, 0.0f, 1.0f, -1.0f);
    c = v3_normalize(&d);
    self->axis = c;
    self->speed = 2184.4666f;
    self->f194 = 0;
    self->ticks = 0;
    self->ang = 0.0f;
    self->state = 0;
    self->len = len;
    self->pos = *POS(self->hero);
    self->pos.z += vflt(self->hero, 0x38);
    self->org = self->pos;
    {
        s16 *ang = &self->hero->ang;
        f32 cs = FUN_00142c98(*ang);

        v3_set(&c, cs, FUN_00142d50(*ang), 0.0f);
    }
    self->fwd = c;
    v3_neg(&c, &self->fwd);
    self->dir = c;
    self->dir.z = -1.0f;
    c = v3_normalize(&self->dir);
    self->grow = 0;
    {
        V3 *p = POS(self->hero);
        s16 *ang = &self->hero->ang;
        f32 cs = FUN_00142c98(*ang);

        v3_set(&f, cs, FUN_00142d50(*ang), 0.0f);
        v3_mul(&e, &f, len);
        v3_add(&c, p, &e);
    }
    self->mark = c;
    if (!self->hero->f3DC) {
        c = self->mark;
        self->mark.z = FUN_001b5610(D_003F7368, &c, 60.0f) + 14.0f;
    }
    self->alpha = 0;
    return self;
}
