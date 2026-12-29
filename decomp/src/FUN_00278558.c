/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDDF8[];
extern void IMaster_construct_00395570(struct Obj *);

struct Obj *DummyMaster_construct(struct Obj *self)
{
    IMaster_construct_00395570(self);
    self->vt = D_003BDDF8;
    return self;
}
