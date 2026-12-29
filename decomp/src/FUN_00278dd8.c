/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BD8E0[];
extern void ICreature_construct_003941f0(struct Obj *);

struct Obj *DummyCreature_construct(struct Obj *self)
{
    ICreature_construct_003941f0(self);
    self->vt = D_003BD8E0;
    return self;
}
