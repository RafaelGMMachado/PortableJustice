/* FUN_0012be40: construtor de um efeito que acompanha um ator (base FUN_0011b358). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 pad; void (*fn)(); } VE;

typedef struct Sub3C {
    s32 a;
    s32 b;
    char x[0x30];
} Sub3C;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p4[0x364];
    s32 index;              /* 0x368 */
    char p36C[0x78];
    s32 f3E4;               /* 0x3E4 */
} Actor;

typedef struct Target { VE *vt; } Target;

typedef struct Eff {
    s32 f0;                 /* 0x00 */
    void *h;                /* 0x04 */
    void *vt;               /* 0x08 */
    f32 step;               /* 0x0C */
    f32 step2;              /* 0x10 */
    s32 frames;             /* 0x14 */
    s32 f18;                /* 0x18 */
    f32 f1C;                /* 0x1C */
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    s32 f30;                /* 0x30 */
    f32 f34;                /* 0x34 */
    s32 f38;                /* 0x38 */
    Sub3C s3C;              /* 0x3C */
} Eff;

typedef struct Entry {
    char p0[0x44];
    f32 lo;                 /* 0x44 */
    f32 hi;                 /* 0x48 */
    char p4C[0x6C];
} Entry;

typedef struct List { s32 head; s32 pad[7]; } List;

extern Entry D_006C2D60[];
extern char D_003B4460[];
extern char D_003F7208[];
extern char D_003CAE98[];

extern void Effect_construct(Eff *, Actor *);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub3C *, V3 *, V3 *);
extern s64 actor_get_flags(Actor *);
extern void *handle_target(void *);
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00322348(V3 *, f32, s16, f32, f32, TargetMask, List *, s32, s32, s32, s32);
extern void FUN_00181bd0(void);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, s32, f32);
extern void list_free_all(List *);

static inline void Sub3C_init(Sub3C *s)
{
    s->a = 0;
    s->b = 0;
    lib_memset(s->x, 0, 0x30);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline Target *target(Actor *a)
{
    VE *e = &a->vt[41];

    return ((Target *(*)(void *))e->fn)((char *)a + e->d);
}

static inline f32 top(Target *t)
{
    VE *e = &t->vt[9];

    return ((f32 (*)(void *))e->fn)((char *)t + e->d);
}

static inline f32 bottom(Target *t)
{
    VE *e = &t->vt[11];

    return ((f32 (*)(void *))e->fn)((char *)t + e->d);
}

static inline V3 *position(void **h)
{
    Target *t = handle_target(h);
    VE *e = &t->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)t + e->d);
}

static inline f32 height(void **h)
{
    Target *t = handle_target(h);
    VE *e = &t->vt[7];

    return ((f32 (*)(void *))e->fn)((char *)t + e->d);
}

static inline void query(V3 *p, f32 r, s16 ang, f32 fov, f32 dist, s64 m, List *l) { FUN_00322348(p, r, ang, fov, dist, m, l, 0, 0, 0, 0); }

Eff *EffectLevelUp_construct(Eff *self, Actor *actor, s32 kind)
{
    V3 zero;
    V3 up;
    V3 pos;
    List list;
    List *lp;
    s64 mask;

    Effect_construct(self, actor);
    self->frames = 0x8D;
    self->vt = D_003B4460;
    self->f30 = kind;
    self->step = 0.0f;
    self->step2 = 0.0f;
    self->f18 = 0;
    self->f38 = 0;
    Sub3C_init(&self->s3C);
    zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
    v3_set(&up, 0.0f, 1.0f, 0.0f);
    FUN_00383760(&self->s3C, &zero, &up);
    {
        f32 h = top(target(actor));

        h -= bottom(target(actor));
        self->step = h / (f32)self->frames;
    }
    if (actor_get_flags(actor) & 0x100000) {
        actor->f3E4 = 1;
        self->step2 = (D_006C2D60[actor->index].hi - D_006C2D60[actor->index].lo) / (f32)self->frames;
    }
    self->f20 = 0.0f;
    self->f24 = 0.0f;
    self->f28 = 0.0f;
    self->f2C = 0.0f;
    self->f1C = 300.0f;
    pos = *position(&self->h);
    pos.z += height(&self->h) * 1.1f;
    {
        void *mem = FUN_0017b380(0xC8);
        f32 h = height(&self->h);

        LightEffect_construct(mem, &pos, 0, 0, 160.0f, 120.0f, 80.0f, 255.0f, 160.0f, 120.0f, 80.0f, 255.0f,
                     h + h, 0.0f, 1.0f, 2.0f);
    }
    mask = ((s64)0xA000 << 22) | 0x20200;
    list.head = 0;
    FUN_00181bb8(&mask);
    lp = &list;
    query(&pos, 600.0f, 0, -1.0f, 0.0f, 0, lp);
    FUN_00181bd0();
    self->f30 = 0;
    self->f34 = 0.75f;
    do { } while (0);
    FUN_001a43f8(lump_get_entry(D_003F7208, D_003CAE98, 1), 0, 1.0f);
    list_free_all(lp);
    return self;
}
