/* Derived constructor: call the base constructor, set the own vtable (+0x4). */
#include "../include/function_names.h"
struct Obj { char pad[0x4]; void *vt; };
extern char D_003C5358[];
extern void TheKeyState_construct(struct Obj *);

struct Obj *TheKeyStateDeath_construct(struct Obj *self)
{
    TheKeyState_construct(self);
    self->vt = D_003C5358;
    return self;
}
