/* g++ 2.95 constructor shape: call the base constructor, set fields and the
   own vtable, and return `this` (daddu $v0,$s0,$zero). */
#include "../include/function_names.h"
struct Obj { char pad[8]; void *vt; unsigned char flags; };
extern char D_003B36A0[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectGlanternFly_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->flags |= 1;
    self->vt = D_003B36A0;
    return self;
}
