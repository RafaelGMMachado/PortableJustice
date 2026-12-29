/* Clears two words; returns the object. */
#include "../include/function_names.h"
struct P { int a, b; };

struct P *HitPointOnlyCreature_v15(struct P *p)
{
    p->a = 0;
    p->b = 0;
    return p;
}
