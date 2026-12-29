/* Constructor that only sets the vtable. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003B6118[];

struct Obj *GadsManager_construct(struct Obj *self)
{
    self->vt = D_003B6118;
    return self;
}
