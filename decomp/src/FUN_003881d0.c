#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct Obj { void *vt; struct V3 v; float f10; unsigned char b14; };
extern char D_003C3710[];
extern struct Obj *IExternalForce_construct_003884f0(struct Obj *a0);

struct Obj *StandardExternalForce_construct_003881d0(struct Obj *arg0, struct Obj *arg1)
{
    IExternalForce_construct_003884f0(arg0);
    __asm__("");
    arg0->vt = D_003C3710;
    arg0->v = arg1->v;
    arg0->f10 = arg1->f10;
    arg0->b14 = arg1->b14;
    return arg0;
}
