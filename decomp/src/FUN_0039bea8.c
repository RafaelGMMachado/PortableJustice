/* Constructor shape: store the vtable pointer (+0x4) and return `this`. */
#include "../include/function_names.h"
struct Obj { int pad; void *vt; };
extern char D_003C5A88[];

struct Obj *GuardianState_construct(struct Obj *self)
{
    self->vt = D_003C5A88;
    return self;
}
