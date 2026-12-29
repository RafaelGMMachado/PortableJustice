#include "../include/function_names.h"
extern char D_003D2A88[];
extern int FUN_0019c6d8(void *);
extern void debug_print(int, void *, int);

int ScriptDummy_v5(void *a, int b)
{
    if (FUN_0019c6d8(a))
        debug_print(4, D_003D2A88, b);
    return 0;
}
