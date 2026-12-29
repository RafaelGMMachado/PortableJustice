#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
struct O { char p[8]; s64 v; };

void LongHashKey_v3(struct O *a, struct O *b)
{
    a->v = b->v;
}
