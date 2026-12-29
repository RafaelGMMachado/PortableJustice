/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B28E0[];
extern void Effect_construct(char *, char *);
extern void ScriptFunction_construct_0019d028(void *, int);
extern void handle_set(void *, int);

char *EffectScriptMsgHurt_construct(char *self, char *actor, int a2)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B28E0;
    ScriptFunction_construct_0019d028(self + 0xC, a2);
    *(int *)(self + 0x18) = 0;
    handle_set(self + 0x18, 0);
    *(int *)(self + 0x1C) = 0;
    return self;
}
