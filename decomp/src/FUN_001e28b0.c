/* FUN_001e28b0: IA de um herói: decide se usa um poder. Monta o contexto (posições, alvos, vida, linha de tiro),
 * pede a nota de cada um dos cinco poderes, ordena e sorteia entre os empatados. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Handle { void *p; } Handle;
typedef struct Node { struct Node *next; s32 p04[2]; void *o; } Node;

typedef struct Ctx {
    V3 p;                   /* 0x00 */
    V2 p2;                  /* 0x0C */
    V3 q;                   /* 0x14 */
    V3 r;                   /* 0x20 */
    V2 r2;                  /* 0x2C */
    f32 f34;
    f32 f38;
    f32 dist1;              /* 0x3C */
    f32 dist2;              /* 0x40 */
    f32 life1;              /* 0x44 */
    f32 life2;              /* 0x48 */
    f32 ray;                /* 0x4C */
    s32 n;                  /* 0x50 */
    void *list[20];         /* 0x54 */
    void *aim;              /* 0xA4 */
    void *foe;              /* 0xA8 */
    void *friend_;          /* 0xAC */
    void *hit;              /* 0xB0 */
    void *self;             /* 0xB4 */
    void *other;            /* 0xB8 */
} Ctx;

typedef struct Power {
    char p000[0x374];
    s32 busy;               /* 0x374 */
    char *vt;               /* 0x378 */
} Power;

typedef struct Choice { s32 score; s32 idx; Power *power; } Choice;

typedef struct Actor {
    char *vt;               /* 0x000 */
    char p004[0x218];
    s16 f21C;               /* 0x21C */
    char p21E[0x4DA];
    char f6F8[4];           /* 0x6F8 */
} Actor;

typedef struct Brain {
    char p000[0x94];
    V3 p;                   /* 0x094 */
    V3 q;                   /* 0x0A0 */
    V3 r;                   /* 0x0AC */
    s32 p0B8;
    Node *near;             /* 0x0BC */
    Handle aim;             /* 0x0C0 */
    s32 p0C4;
    Handle foe;             /* 0x0C8 */
    Handle friend_;         /* 0x0CC */
    s32 p0D0;
    f32 fD4;                /* 0x0D4 */
    s32 p0D8;
    f32 fDC;                /* 0x0DC */
    char p0E0[0x5C];
    Actor *actor;           /* 0x13C */
    Actor *other;           /* 0x140 */
    char p144[8];
    Handle h14C;            /* 0x14C */
    char p150[8];
    s32 slot;               /* 0x158 */
    char p15C[0xC];
    s32 f168;               /* 0x168 */
    char p16C[0xC];
    Power *power;           /* 0x178 */
    u32 use : 1;            /* 0x17C */
    u32 kind : 4;
    u32 idx : 3;
    u32 rest : 24;
    char p180[0x24];
    Choice choice[6];       /* 0x1A4 */
    s32 p1EC[3];
    f32 f1F8;               /* 0x1F8 */
} Brain;

typedef struct Hero { char p00[0x44]; f32 f44; char p48[0x70]; } Hero;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFIP)(void *, void *);
typedef s32 (*PFIPI)(void *, void *, s32);
typedef void (*PFVIV)(void *, s32, BYREF(V3));

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define HEIGHT(o) VCALL(PFF, o, 0x38)
#define LIFE(o) (VCALL(PFF, VCALL(PFP, o, 0x148), 0x58) / VCALL(PFF, VCALL(PFP, o, 0x148), 0x48))

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;
extern s32 D_003F7368;
extern u32 D_003F7F60;
extern Hero D_006C2D60[];

extern f32 sqrtf(f32);
extern s32 FUN_001d2720(void *);
extern s32 FUN_001c76f0(void *);
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern void *lib_memset(void *, s32, s32);
extern f32 FUN_001bc918(s32, V3 *, V3 *, f32, void *, void **, s32, s32, s32, s32, s32);
extern Power *FUN_001cd088(s32, s32);
extern u32 FUN_001cd120(s32, s32);
extern void lib_qsort(void *, u32, u32, s32 (*)(const void *, const void *));
extern s32 func_001E2888(const void *, const void *);

static inline void v2_zero(V2 *v) { v->x = 0.0f; v->y = 0.0f; }
static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }
static inline s32 irnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline void *h_get(Handle *h) { return h->p ? handle_target(h) : 0; }

static inline s32 h_has(Handle *h, s64 m) { return h->p && (actor_get_flags(handle_target(h)) & m); }
static inline void ctx_init(Ctx *c)
{
    v3_zero(&c->p);
    v2_zero(&c->p2);
    v3_zero(&c->q);
    v3_zero(&c->r);
    v2_zero(&c->r2);
    lib_memset(c, 0, sizeof(Ctx));
}
static inline void ctx_clear(Ctx *c) { lib_memset(c, 0, 0xBC); }

static inline u32 level(u32 lvl)
{
    u32 k = D_003F7F60;
    u32 m = 4;

    if (k - 1 > m)
        k = lvl;
    return k;
}

/* avisa o ator para olhar para o alvo do handle */
#define LOOK(h) { \
    char *o_ = (char *)self->actor; \
    VE *e_ = VENT(o_, 0x180); \
    o_ += e_->d; \
    a = *POS(FUN_0025a298(h)); \
    ((PFVIV)e_->f)(o_, 0, BYREF_ARG(a)); }

s32 FUN_001e28b0(Brain *self)
{
    Ctx ctx;
    V3 a, b;
    void *hit;
    s32 i, j, t, n, pick, idx;
    Handle *h14;
    Power *p;

    if (D_006C2D60[self->slot].f44 <= 0.5f)
        return 0;
    if (!FUN_001d2720(self->actor->f6F8) && self->actor->f21C > 0)
        return 0;
    if (FUN_001c76f0(self->actor))
        return 0;
    h14 = &self->h14C;
    if (h14->p && (actor_get_flags(handle_target(h14)) & ((s64)0x8000 << 18)))
        return 0;
    lib_memset(self->choice, 0, sizeof(self->choice));
    ctx_init(&ctx);
    ctx_clear(&ctx);
    ctx.other = self->other;
    ctx.self = self->actor;
    ctx.friend_ = h_get(&self->friend_);
    ctx.q = self->q;
    ctx.aim = h_get(&self->aim);
    ctx.f38 = self->fDC;
    ctx.p = self->p;
    v2_set(&ctx.p2, self->p.x, self->p.y);
    ctx.foe = h_get(&self->foe);
    lib_memset(ctx.list, 0, sizeof(ctx.list));
    {
        Node *q;

        for (n = 0, q = self->near; q && n < 20; q = q->next, n++)
            ctx.list[n] = q->o;
        ctx.n = n;
    }
    ctx.r = self->r;
    v2_set(&ctx.r2, self->r.x, self->r.y);
    ctx.f34 = self->fD4;
    ctx.dist1 = ctx.foe ? ({ v3_dif(&a, POS(ctx.foe), POS(self->actor)); v3_len(&a); }) : 9999999.0f;
    ctx.dist2 = ctx.friend_ ? ({ v3_dif(&a, POS(ctx.friend_), POS(self->actor)); v3_len(&a); }) : 9999999.0f;
    ctx.life1 = LIFE(self->actor);
    ctx.life2 = LIFE(self->other);
    ctx.hit = 0;
    ctx.ray = 0.0f;
    if (ctx.aim) {
        a = *POS(self->actor);
        a.z += HEIGHT(self->actor) * 0.75f;
        v3_dif(&b, POS(ctx.aim), POS(self->actor));
        ctx.ray = FUN_001bc918(D_003F7368, &a, &b, 1.0f, self->actor, &hit, 3, 0, 1, 0, 1);
        ctx.hit = hit;
    }
    for (i = 0; i < 5; i++) {
        Power *p;

        self->choice[i].power = 0;
        self->choice[i].score = -1;
        self->choice[i].idx = i;
        p = FUN_001cd088(self->slot, i);
        if (p) {
            u32 lvl = level(FUN_001cd120(self->slot, i));
            VE *e = (VE *)(p->vt + 0x18);

            if (((PFIPI)e->f)((char *)p + e->d, self->actor, lvl)) {
                char *o;

                e = (VE *)(p->vt + 0x40);
                o = (char *)p + e->d;
                if (((PFIP)e->f)(o, h_get(&self->h14C)) && !p->busy) {
                    e = (VE *)(p->vt + 0x30);
                    self->choice[i].score = ((PFIP)e->f)((char *)p + e->d, &ctx);
                    self->choice[i].power = p;
                }
            }
        }
    }
    self->choice[5].score = (s32)(self->f1F8 * self->f168);
    self->choice[5].idx = -1;
    self->choice[5].power = 0;
    lib_qsort(self->choice, 6, sizeof(Choice), func_001E2888);
    if (self->choice[0].score <= 0)
        return 0;
    if (self->choice[0].idx == -1)
        return 0;
    t = 0;
    j = 0;
    do {
        j++;
        t++;
    } while (j < 5 && self->choice[j].score == self->choice[0].score);
    if (t >= 2)
        pick = irnd() % (t - 1);
    else
        pick = 0;
    p = self->choice[pick].power;
    idx = self->choice[pick].idx;
    if (!p)
        return 0;
    if (self->foe.p)
        LOOK(&self->foe)
    else if (self->aim.p)
        LOOK(&self->aim)
    self->power = p;
    self->kind = 2;
    self->idx = idx;
    self->use = 1;
    return 1;
}
