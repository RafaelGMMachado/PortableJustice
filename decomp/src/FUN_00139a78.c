/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B2828[];
extern void Effect_construct(char *, char *);
extern void ScriptFunction_construct_0019d028(void *, int);

char *EffectScriptMsgRun_construct(char *self, char *actor, int a2)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B2828;
    ScriptFunction_construct_0019d028(self + 0xC, a2);
    *(int *)(self + 0x18) = 0;
    return self;
}
