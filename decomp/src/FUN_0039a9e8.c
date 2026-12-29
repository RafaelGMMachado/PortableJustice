/* Constructor: base constructor, then the vtable of this class; returns this. */
#include "../include/function_names.h"
struct Obj { char pad[8]; void *vt; };
extern char D_003C3E20[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectFireResistance_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003C3E20;
    return self;
}
