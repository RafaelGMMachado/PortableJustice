/* Hypothesis: deleting destructor with vtable at +0x14. */
#include "../include/function_names.h"
struct O { char p[0x14]; char *vt; };
extern char D_003B8EE8[];
extern void FUN_0017c7e8(struct O *);

void Power_StateManager_destroy(struct O *self, int flags)
{
    self->vt = D_003B8EE8;
    if (flags & 1)
        FUN_0017c7e8(self);
}
