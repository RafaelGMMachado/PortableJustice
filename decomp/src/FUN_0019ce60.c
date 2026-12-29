#include "../include/function_names.h"
extern int FUN_0019c6d8(void);
extern void debug_print(int, char *, int);
extern void ScriptFunction_construct_0019d000(void *);
extern char D_003D29F0[];

void *ScriptDummy_v1(void *self, int a1, int a2)
{
    if (FUN_0019c6d8())
        debug_print(4, D_003D29F0, a2);
    ScriptFunction_construct_0019d000(self);
    return self;
}
