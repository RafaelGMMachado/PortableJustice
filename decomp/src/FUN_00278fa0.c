#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BD6E8[];
extern void GameObject_construct_00188710(struct Obj *, int);

struct Obj *DummyActor_construct(struct Obj *self)
{
    GameObject_construct_00188710(self, 0);
    self->vt = D_003BD6E8;
    return self;
}
