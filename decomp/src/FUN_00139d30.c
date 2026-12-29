/* Constructor: base constructor, then the vtable of this class; returns this. */
#include "../include/function_names.h"
struct Obj { char pad[8]; void *vt; };
extern char D_003B2770[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectHoney_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B2770;
    return self;
}
