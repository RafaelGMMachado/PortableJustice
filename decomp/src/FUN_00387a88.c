/* Derived constructor: call the base constructor, set the own vtable (+0xC). */
#include "../include/function_names.h"
struct Obj { char pad[0xC]; void *vt; };
extern char D_003B7EC8[];
extern void PlayerState_construct_00388370(struct Obj *, void *);

struct Obj *PlayerStateKnockDown_construct_00387a88(struct Obj *self, void *src)
{
    PlayerState_construct_00388370(self, src);
    self->vt = D_003B7EC8;
    return self;
}
