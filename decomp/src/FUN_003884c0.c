/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6C28[];

struct Obj *IModel_construct_003884c0(struct Obj *self)
{
    self->vt = D_003B6C28;
    return self;
}
