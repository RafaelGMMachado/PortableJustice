/* Hypothesis: constructor: base constructor, then vtable. */
#include "../include/function_names.h"
struct O { char *vt; };
extern char D_003BDEE8[];
extern struct O *IExternalForce_construct_00395618(struct O *);

struct O *DummyExternalForce_construct(struct O *o)
{
    IExternalForce_construct_00395618(o);
    o->vt = D_003BDEE8;
    return o;
}
