/* Key equality. */
#include "../include/function_names.h"
struct Key { int x0; int a; int b; int c; int h; };

int CellHashKey_v2(struct Key *x, struct Key *y)
{
    return x->a == y->a && x->b == y->b && x->c == y->c;
}
