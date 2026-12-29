/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDD88[];
extern void IAnimation_construct_00394d90(struct Obj *);

struct Obj *DummyAnimation_construct(struct Obj *self)
{
    IAnimation_construct_00394d90(self);
    self->vt = D_003BDD88;
    return self;
}
