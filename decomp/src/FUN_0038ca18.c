#include "../include/function_names.h"
struct O { int x0; void *x4; };
extern int lib_strcasecmp(void *, void *);

int AnsiHashKey_v2(struct O *a, struct O *b)
{
    return lib_strcasecmp(a->x4, b->x4) == 0;
}
