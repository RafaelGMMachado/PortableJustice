/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6DF8[];

struct Obj *IAnimation_construct_00388758(struct Obj *self)
{
    self->vt = D_003B6DF8;
    return self;
}
