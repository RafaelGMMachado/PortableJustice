#include "../include/function_names.h"
struct O { int p; int v; };

void AnsiHashKey_v3(struct O *a, struct O *b)
{
    a->v = b->v;
}
