/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDB90[];
extern void IAction_construct(struct Obj *);

struct Obj *DummyAction_construct(struct Obj *self)
{
    IAction_construct(self);
    self->vt = D_003BDB90;
    return self;
}
