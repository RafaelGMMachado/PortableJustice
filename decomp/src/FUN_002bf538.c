#include "../include/function_names.h"
extern char D_003C3008[];
extern void IScripting_construct(char *);
extern void ScriptFunction_construct_0019d000(char *);

char *StandardScripting_construct(char *self)
{
    IScripting_construct(self);
    *(int *)(self + 4) = 0;
    *(char **)self = D_003C3008;
    ScriptFunction_construct_0019d000(self + 8);
    ScriptFunction_construct_0019d000(self + 0x14);
    *(int *)(self + 0x20) = 0;
    ScriptFunction_construct_0019d000(self + 0x24);
    ScriptFunction_construct_0019d000(self + 0x30);
    *(int *)(self + 0x3C) = 0;
    return self;
}
