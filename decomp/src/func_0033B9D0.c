#include "../include/function_names.h"
struct O { char p[0x7C]; int *f; };

void FShape_v7(struct O *o, int a)
{
    if (o->f)
        *o->f = a;
}
