#include "../include/function_names.h"
struct O { char p[0xC]; char *vt; };
extern char D_003B7EC8[];
extern void PlayerState_construct_0038d2a8(struct O *);

struct O *PlayerStateKnockDown_construct_0038d2f8(struct O *o)
{
    PlayerState_construct_0038d2a8(o);
    o->vt = D_003B7EC8;
    return o;
}
