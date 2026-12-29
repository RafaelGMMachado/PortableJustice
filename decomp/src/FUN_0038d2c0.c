#include "../include/function_names.h"
struct O { char p[0xC]; char *vt; };
extern char D_003B7DE0[];
extern void PlayerState_construct_0038d2a8(struct O *);

struct O *PlayerStateHitReact_construct_0038d2c0(struct O *o)
{
    PlayerState_construct_0038d2a8(o);
    o->vt = D_003B7DE0;
    return o;
}
