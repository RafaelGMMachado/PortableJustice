/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDE80[];
extern void ISlave_construct(struct Obj *);

struct Obj *DummySlave_construct(struct Obj *self)
{
    ISlave_construct(self);
    self->vt = D_003BDE80;
    return self;
}
