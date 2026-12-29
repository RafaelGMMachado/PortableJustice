#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Actor {
    VEntry *vt;
} Actor;

typedef struct Obj {
    s32 f0;
    s32 f4;
    void *vt;
    s32 fC;
    V3 pos;
    V3 target;
    s32 f28;
    s32 f2C;
    s32 f30;
} Obj;

extern char D_003B2B08[];
extern void Effect_construct(Obj *, Actor *);

typedef V3 *(*GetPosFn)(void *);
typedef f32 (*GetHeightFn)(void *);

#define VENT(o, off) ((VEntry *)((char *)(o)->vt + (off)))

static inline void V3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

Obj *EffectMarsLamp_construct(Obj *self, Actor *actor, s32 kind)
{
    Effect_construct(self, actor);
    self->fC = kind;
    self->vt = D_003B2B08;
    V3_zero(&self->pos);
    V3_zero(&self->target);
    self->f28 = 0x18;
    self->pos = *((GetPosFn)VENT(actor, 8)->f)((char *)actor + VENT(actor, 8)->d);
    self->target = self->pos;
    self->target.z += ((GetHeightFn)VENT(actor, 0x38)->f)((char *)actor + VENT(actor, 0x38)->d);
    if (kind == 2)
        self->target.z -= 50.0f;
    self->f2C = 0;
    self->f30 = 0;
    return self;
}
