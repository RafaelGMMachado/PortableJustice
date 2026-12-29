#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor Actor;

typedef struct Sub {
    s32 f0;
    s32 f4;
    char data[0x30];
} Sub;

typedef struct Obj {
    s32 f0;
    s32 f4;
    void *vt;
    u8 flags;
    Sub sub;
} Obj;

extern char D_003B3BA8[];
extern void Effect_construct(Obj *, Actor *);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00383760(Sub *, V3 *, V3 *);

static inline void V3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Sub_init(Sub *s)
{
    V3 a;
    V3 b;

    s->f0 = 0;
    s->f4 = 0;
    lib_memset(s->data, 0, 0x30);
    V3_set(&a, 0.0f, 0.0f, 0.0f);
    V3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(s, &a, &b);
}

Obj *EffectZatannaBlock_construct(Obj *self, Actor *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B3BA8;
    self->flags |= 1;
    self->flags &= 0xF1;
    Sub_init(&self->sub);
    return self;
}
