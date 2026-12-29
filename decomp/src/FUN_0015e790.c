/* Copy constructor through FUN_0015e6a0. */
#include "../include/function_names.h"
struct Key { int x0; int a; int b; int c; int h; };
extern void FUN_0015e6a0(struct Key *, int, int, int);

void CellHashKey_v3(struct Key *k, struct Key *src)
{
    FUN_0015e6a0(k, src->a, src->b, src->c);
}
