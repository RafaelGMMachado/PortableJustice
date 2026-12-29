/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BD970[];
extern void IModel_construct_003955e8(struct Obj *);

struct Obj *DummyModel_construct(struct Obj *self)
{
    IModel_construct_003955e8(self);
    self->vt = D_003BD970;
    return self;
}
