/* Hypothesis: zero three words, return this. */
#include "../include/function_names.h"
struct O { int a; int b; int c; };

struct O *DummySteering_v5(struct O *o)
{
    o->a = 0;
    o->b = 0;
    o->c = 0;
    return o;
}
