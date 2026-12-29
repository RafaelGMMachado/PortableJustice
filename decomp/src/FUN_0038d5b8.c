#include "../include/function_names.h"
struct O { char p[0xC]; char *vt; };
extern char D_003B69C0[];
extern void PlayerState_construct_0038d2a8(struct O *);

struct O *PlayerStateTemp_construct_0038d5b8(struct O *o)
{
    PlayerState_construct_0038d2a8(o);
    o->vt = D_003B69C0;
    return o;
}
