/* Constructor-like: stores a vtable pointer and returns this. */
#include "../include/function_names.h"
struct O { char *vt; };
extern char D_003B7578[];

struct O *StringManager_construct(struct O *o)
{
    o->vt = D_003B7578;
    return o;
}
