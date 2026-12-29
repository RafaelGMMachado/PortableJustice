/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B2828[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void ScriptFunction_destroy(void *, int);

void EffectScriptMsgRun_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B2828;
    ScriptFunction_destroy(self + 0xC, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
