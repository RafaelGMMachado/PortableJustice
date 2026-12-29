#include "../include/function_names.h"
struct V2 { float x, y; };
struct V3 { float x, y, z; };
struct Obj { int a, b, c; void *vt; unsigned char f10; int f14; float f18; struct V2 v2; struct V3 v3; };
struct Obj *PlayerState_construct_00388370(struct Obj *a0, struct Obj *a1);
extern char D_003B7E90[];

struct Obj *PlayerStateKnockBack_construct_00387b58(struct Obj *arg0, struct Obj *arg1) {
    PlayerState_construct_00388370(arg0, arg1);
    arg0->vt = D_003B7E90;
    arg0->f10 = arg1->f10;
    arg0->f14 = arg1->f14;
    arg0->f18 = arg1->f18;
    arg0->v2 = arg1->v2;
    arg0->v3 = arg1->v3;
    return arg0;
}
