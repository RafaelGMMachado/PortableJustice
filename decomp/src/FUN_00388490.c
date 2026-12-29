/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6D48[];

struct Obj *IBody_construct_00388490(struct Obj *self)
{
    self->vt = D_003B6D48;
    return self;
}
