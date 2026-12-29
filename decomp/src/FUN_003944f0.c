#include "../include/function_names.h"
struct VE { short delta; short idx; void (*fn)(char *); };
struct O { struct VE *vt; };
extern char D_006C7400[];
extern struct O *DummyActor_v36(void *);

void ImmobileBehavior_v12(void)
{
    struct O *o = DummyActor_v36(D_006C7400);
    o->vt[12].fn((char *)o + o->vt[12].delta);
}
