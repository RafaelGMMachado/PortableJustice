/* Constructor: base constructor, then the vtable of this class; returns this. */
#include "../include/function_names.h"
struct Obj { char pad[8]; void *vt; };
extern char D_003B2268[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectDarkseid_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B2268;
    return self;
}
