/* Hypothesis: g++ 2.95 deleting destructor with the vtable pointer at +0x378
   (set own vtable, destroy the member at +0x308, delete if bit 0). */
#include "../include/function_names.h"
struct Obj { char pad[0x308]; char member[0x70]; void *vt; };
extern char D_003B7200[];
extern void PowerData_destroy(void *, int);
extern void FUN_0017c7e8(struct Obj *);

void SkillExplodingBowShot_v1(struct Obj *self, int flags)
{
    self->vt = D_003B7200;
    PowerData_destroy(self->member, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
