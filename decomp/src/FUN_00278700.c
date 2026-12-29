/* g++ 2.95 constructor: base constructor, own vtable, returns `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDCC0[];
extern void IActivityMetrics_construct(struct Obj *);

struct Obj *DummyActivityMetrics_construct(struct Obj *self)
{
    IActivityMetrics_construct(self);
    self->vt = D_003BDCC0;
    return self;
}
