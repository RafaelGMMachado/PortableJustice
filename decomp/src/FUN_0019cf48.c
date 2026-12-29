#include "../include/function_names.h"
extern char D_003D2A68[];
extern int FUN_0019c6d8(void *);
extern void debug_print(int, void *, int);

int ScriptDummy_v4(void *a, int b)
{
    if (FUN_0019c6d8(a))
        debug_print(4, D_003D2A68, b);
    return 0;
}
