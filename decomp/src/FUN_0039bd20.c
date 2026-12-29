/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
#include "../include/function_names.h"
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C5BF0[];
extern void GuardianState_construct(struct Obj *);

struct Obj *GuardianDeathState_construct(struct Obj *self)
{
    GuardianState_construct(self);
    self->vt = D_003C5BF0;
    return self;
}
