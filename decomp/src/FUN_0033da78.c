/* Hypothesis: g++ 2.95 deleting destructor with the vtable pointer at +0x2C
   (set own vtable, destroy member/base, restore base vtable, delete if bit 0). */
#include "../include/function_names.h"
struct Obj { char pad[0x2c]; void *vt; };
extern char D_003C80C8[];
extern char D_003C7BA0[];
extern void FTextField_v31(struct Obj *);
extern void FUN_0017c7e8(struct Obj *);

void FTextField_destroy(struct Obj *self, int flags)
{
    self->vt = D_003C80C8;
    FTextField_v31(self);
    self->vt = D_003C7BA0;
    if (flags & 1)
        FUN_0017c7e8(self);
}
