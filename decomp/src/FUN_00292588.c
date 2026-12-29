#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Sub18 { s32 a; s32 b; u8 c; u8 d; } Sub18;
typedef struct Sub48 { s32 a; s32 b; s32 c; } Sub48;
typedef struct Sub54 { s32 a; s32 b; } Sub54;

typedef struct Obj {
    s32 f0;
    void *f4;
    s32 f8;
    f32 fC;
    void *vt;
    s32 f14;
    Sub18 s18;
    char pad24[0x24];
    Sub48 s48;
    Sub54 s54;
    char f5C[0x30];
} Obj;

typedef struct Actor Actor;

extern char D_003BEDE8[];
extern void ProjectileEffect_construct(Obj *, Actor *, s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub54 *, V3 *, V3 *);
extern s64 actor_get_flags(Actor *);
extern void FUN_00188fd0(Actor *, s64);

static inline void Members_init(Sub18 *p, Sub48 *q)
{
    p->a = 0;
    p->b = 0;
    q->a = 0;
    q->b = 0;
    q->c = 0;
    p->c = 0;
    p->d = 0;
}
static inline void Sub54_init(Sub54 *p)
{
    p->a = 0;
    p->b = 0;
}

static inline void V3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *PlasmaBoltEffect_construct(Obj *self, Actor *actor, s32 a2)
{
    V3 pos;
    V3 up;

    ProjectileEffect_construct(self, actor, a2);
    self->vt = D_003BEDE8;
    self->f14 = 1;
    Members_init(&self->s18, &self->s48);
    Sub54_init(&self->s54);
    lib_memset(self->f5C, 0, 0x30);
    V3_set(&pos, 0.0f, 0.0f, 0.0f);
    V3_set(&up, 0.0f, 1.0f, 0.0f);
    FUN_00383760(&self->s54, &pos, &up);
    FUN_00188fd0(actor, actor_get_flags(actor) | ((s64)0x8000 << 20));
    self->fC = 0.33f;
    return self;
}
