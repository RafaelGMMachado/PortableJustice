/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B7108[];

struct Obj *IScript_construct(struct Obj *self)
{
    self->vt = D_003B7108;
    return self;
}
