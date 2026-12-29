/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6AB8[];

struct Obj *IMaster_construct_003881a0(struct Obj *self)
{
    self->vt = D_003B6AB8;
    return self;
}
