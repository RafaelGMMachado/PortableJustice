/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDAA0[];
extern void IBehavior_construct_003941d8(struct Obj *);

struct Obj *DummyBehavior_construct(struct Obj *self)
{
    IBehavior_construct_003941d8(self);
    self->vt = D_003BDAA0;
    return self;
}
