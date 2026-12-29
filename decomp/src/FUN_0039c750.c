/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
#include "../include/function_names.h"
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C6948[];
extern void WMLeaderState_construct(struct Obj *);

struct Obj *WMLeaderStateShocked_construct(struct Obj *self)
{
    WMLeaderState_construct(self);
    self->vt = D_003C6948;
    return self;
}
