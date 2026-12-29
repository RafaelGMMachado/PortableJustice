#include "../include/function_names.h"
struct Obj { int a0; int a4; char *vt; };
extern char D_003B4F38[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectNoBunny_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B4F38;
    return self;
}
