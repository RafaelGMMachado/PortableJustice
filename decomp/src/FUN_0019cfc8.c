#include "../include/function_names.h"
extern char D_003D2AB0[];
extern int FUN_0019c6d8(void *);
extern void debug_print(int, void *);

int ScriptDummy_v7(void *a)
{
    if (FUN_0019c6d8(a))
        debug_print(4, D_003D2AB0);
    return 0;
}
