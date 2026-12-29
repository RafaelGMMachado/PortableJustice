#include "../include/function_names.h"
extern char D_003C3008[];
extern void ScriptFunction_destroy(char *, int);
extern void FUN_0017c7e8(char *);

void StandardScripting_destroy(char *self, int flags)
{
    *(char **)self = D_003C3008;
    ScriptFunction_destroy(self + 0x30, 2);
    ScriptFunction_destroy(self + 0x24, 2);
    ScriptFunction_destroy(self + 0x14, 2);
    ScriptFunction_destroy(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
