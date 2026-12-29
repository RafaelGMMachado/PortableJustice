#include "../include/function_names.h"
struct O { char p[0xC]; char *vt; int a; int b; int c; };
extern char D_003B81D0[];
extern void PlayerState_construct_0038d2a8(struct O *);

struct O *PlayerBotStateKnockBack_construct(struct O *o)
{
    PlayerState_construct_0038d2a8(o);
    o->a = 0;
    o->vt = D_003B81D0;
    o->b = 0;
    o->c = 0;
    return o;
}
