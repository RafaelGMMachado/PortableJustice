#include "../include/function_names.h"
struct Obj { int a0; int a4; char *vt; };
extern char D_003B3530[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectRecycleActor_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B3530;
    return self;
}
