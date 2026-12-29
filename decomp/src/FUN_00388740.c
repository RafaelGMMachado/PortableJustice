/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6E60[];

struct Obj *ISteering_construct_00388740(struct Obj *self)
{
    self->vt = D_003B6E60;
    return self;
}
