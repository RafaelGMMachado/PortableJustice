/* Hypothesis: constructor: base constructor, then vtable. */
#include "../include/function_names.h"
struct O { char *vt; };
extern char D_003BDF60[];
extern struct O *ISteering_construct_003941a8(struct O *);

struct O *DummySteering_construct(struct O *o)
{
    ISteering_construct_003941a8(o);
    o->vt = D_003BDF60;
    return o;
}
