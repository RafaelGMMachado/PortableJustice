#include "../include/function_names.h"
struct O { int a; int b; int c; void *vt; };
extern char D_003B7020[];

struct O *StopWatch_construct(struct O *o)
{
    o->a = 0;
    o->vt = D_003B7020;
    o->b = 0;
    o->c = 0;
    return o;
}
