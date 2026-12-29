/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6250[];

struct Obj *IHashKey_construct(struct Obj *self)
{
    self->vt = D_003B6250;
    return self;
}
