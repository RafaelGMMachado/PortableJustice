#include "../include/function_names.h"
struct O { char p[0xC]; char *vt; int a; char q[8]; int b; };
extern char D_003B7D00[];
extern void PlayerState_construct_0038d2a8(struct O *);

struct O *PlayerStateFalling_construct_001d3348(struct O *o)
{
    PlayerState_construct_0038d2a8(o);
    o->a = 0;
    o->vt = D_003B7D00;
    o->b = 0;
    return o;
}
