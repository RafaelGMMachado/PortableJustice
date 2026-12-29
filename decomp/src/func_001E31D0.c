#include "../include/function_names.h"
struct O { char p[0x180]; int v; };

void StandardPlayerBot_v9(struct O *o, int x)
{
    o->v = x ? 2 : 1;
}
