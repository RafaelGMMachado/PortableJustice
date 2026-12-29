/* Hypothesis: virtual call (vtable at +0) on the object from FUN_00279030.
   One temporary holds the vtable and then the method (map rule reuse-temp). */
#include "../include/function_names.h"
extern char D_006C7400[];
extern char *DummyActor_v36(void *);

void CreatureBehavior_v11(void)
{
    char *o = DummyActor_v36(D_006C7400);
    int t = *(int *)o;
    int delta = *(short *)(t + 0x48);
    t = *(int *)(t + 0x4C);
    ((void (*)())t)(o + delta);
}
