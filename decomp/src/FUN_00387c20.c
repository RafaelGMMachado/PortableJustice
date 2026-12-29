#include "../include/function_names.h"
struct Obj { int a, b, c; void *vt; int w10, w14; float f18; int w1c, w20; };
extern char D_003B7C90[];
extern struct Obj *PlayerState_construct_00388370(struct Obj *a0, struct Obj *a1);

struct Obj *PlayerStateCasting_construct_00387c20(struct Obj *arg0, struct Obj *arg1)
{
    PlayerState_construct_00388370(arg0, arg1);
    arg0->vt = D_003B7C90;
    arg0->w10 = arg1->w10;
    arg0->w14 = arg1->w14;
    arg0->f18 = arg1->f18;
    arg0->w1c = arg1->w1c;
    arg0->w20 = arg1->w20;
    return arg0;
}
