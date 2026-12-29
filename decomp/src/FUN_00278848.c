/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDC20[];
extern void ITarget_construct(struct Obj *);

struct Obj *DummyTarget_construct(struct Obj *self)
{
    ITarget_construct(self);
    self->vt = D_003BDC20;
    return self;
}
