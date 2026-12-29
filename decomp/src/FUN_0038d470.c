#include "../include/function_names.h"
struct O { char p[0xC]; char *vt; };
extern char D_003B7D38[];
extern void PlayerState_construct_0038d2a8(struct O *);

struct O *PlayerStateFlying_construct_0038d470(struct O *o)
{
    PlayerState_construct_0038d2a8(o);
    o->vt = D_003B7D38;
    return o;
}
