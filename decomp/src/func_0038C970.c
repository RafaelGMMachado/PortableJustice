#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
struct Obj { int pad[2]; s64 v; };

int LongHashKey_v2(struct Obj *a, struct Obj *b)
{
    return a->v == b->v;
}
