#include "../include/function_names.h"
struct O { int x0; void *x4; };
extern int FUN_001487c0(void *, void *);

int UnicodeHashKey_v2(struct O *a, struct O *b)
{
    return FUN_001487c0(a->x4, b->x4) == 0;
}
