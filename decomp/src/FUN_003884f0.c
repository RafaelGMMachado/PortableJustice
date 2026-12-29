/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6B38[];

struct Obj *IExternalForce_construct_003884f0(struct Obj *self)
{
    self->vt = D_003B6B38;
    return self;
}
