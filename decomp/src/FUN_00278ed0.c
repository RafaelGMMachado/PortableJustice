/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BD858[];
extern void IEffects_construct_00395600(struct Obj *);

struct Obj *DummyEffects_construct(struct Obj *self)
{
    IEffects_construct_00395600(self);
    self->vt = D_003BD858;
    return self;
}
