/* Copies the member at +0xC and returns 0. */
#include "../include/function_names.h"
extern void FUN_0019d0c0(char *, char *);

int EffectScriptMsgHurt_v10(char *a, char *b)
{
    FUN_0019d0c0(a + 0xC, b + 0xC);
    return 0;
}
