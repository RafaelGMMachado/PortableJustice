/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDB20[];
extern void IBehaviorThread_construct(struct Obj *);

struct Obj *DummyBehaviorThread_construct(struct Obj *self)
{
    IBehaviorThread_construct(self);
    self->vt = D_003BDB20;
    return self;
}
