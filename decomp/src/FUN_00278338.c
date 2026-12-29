/* Deleting destructor: reset the vtable, free when bit 0 is set. */
#include "../include/function_names.h"
struct Obj { void *vt; };
extern char D_003BDF60[];
extern void FUN_0017c7e8(struct Obj *);

void DummySteering_destroy(struct Obj *self, int flags)
{
    self->vt = D_003BDF60;
    if (flags & 1)
        FUN_0017c7e8(self);
}
