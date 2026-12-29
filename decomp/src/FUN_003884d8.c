/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6BA8[];

struct Obj *IEffects_construct_003884d8(struct Obj *self)
{
    self->vt = D_003B6BA8;
    return self;
}
