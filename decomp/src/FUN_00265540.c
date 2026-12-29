#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Sub18 { s32 a; s32 b; u8 c; u8 d; } Sub18;
typedef struct Sub48 { s32 a; s32 b; s32 c; } Sub48;

typedef struct Actor Actor;

typedef struct Obj {
    s32 f0;
    s32 f4;
    void *vt;
    u8 bC;
    s32 f10;
    s32 f14;
    Sub18 s18;
    char pad24[0x24];
    Sub48 s48;
    char pad54[0x38];
    s8 b8C;
} Obj;

extern char D_003BBFA8[];
extern void Effect_construct(Obj *, Actor *);
extern void FUN_00265a00(Obj *);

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

Obj *EffectLightHalo_construct(Obj *self, Actor *actor, s32 kind)
{
    Effect_construct(self, actor);
    self->bC = kind;
    self->vt = D_003BBFA8;
    self->f10 = 0;
    self->f14 = 0;
    Members_init(&self->s18, &self->s48);
    self->b8C = -1;
    FUN_00265a00(self);
    return self;
}
