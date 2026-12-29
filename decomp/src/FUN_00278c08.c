/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDA20[];
extern void IScripting_construct(struct Obj *);

struct Obj *DummyScripting_construct(struct Obj *self)
{
    IScripting_construct(self);
    self->vt = D_003BDA20;
    return self;
}
