#include "../include/function_names.h"
struct Obj { int a; void *p4; int pad8, padc; char *vt; int pad14; char sub[4]; };
extern char D_003BF368[];
extern char D_003BF768[];
extern void FUN_001730e0(void *, int);
extern void FUN_0017c7e8(void *);

void BrainiacLightningBallEffect_destroy(struct Obj *o, int flags)
{
    o->vt = D_003BF368;
    FUN_001730e0(o->sub, 2);
    o->vt = D_003BF768;
    FUN_0017c7e8(o->p4);
    if (flags & 1) {
        FUN_0017c7e8(o);
    }
}
