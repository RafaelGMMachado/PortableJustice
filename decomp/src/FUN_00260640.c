/* Hypothesis: calls with a string. */
#include "../include/function_names.h"
struct A { int p; int f4; };
extern char D_003E1ED8[];
extern void debug_print(int, char *, int);

int FUN_00260640(void *a, struct A *b)
{
    debug_print(4, D_003E1ED8, b->f4);
    return 0;
}
