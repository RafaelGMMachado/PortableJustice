#include "../include/function_names.h"
struct V { int a; int b; int c; };
struct O { int p; struct V v; };

struct V *StandardExternalForce_v5(struct V *d, struct O *s)
{
    *d = s->v;
    return d;
}
