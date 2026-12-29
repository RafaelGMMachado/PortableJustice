#include "../include/function_names.h"
typedef struct { char pad[0xC]; char *vt; int x10; int x14; int x18; int x1C; int x20; } Obj;
extern char D_003B7C90[];
extern void PlayerState_construct_0038d2a8(Obj *);

Obj *PlayerStateCasting_construct_001d2370(Obj *o)
{
    PlayerState_construct_0038d2a8(o);
    o->vt = D_003B7C90;
    o->x10 = -1;
    o->x14 = 0;
    o->x1C = 0;
    o->x20 = 0;
    return o;
}
