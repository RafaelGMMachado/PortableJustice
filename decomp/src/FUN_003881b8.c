/* Constructor shape: store the vtable pointer and return `this`. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6A30[];

struct Obj *ICreature_construct_003881b8(struct Obj *self)
{
    self->vt = D_003B6A30;
    return self;
}
