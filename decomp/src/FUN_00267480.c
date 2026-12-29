/* Hypothesis: forward this+4. */
#include "../include/function_names.h"
extern void NoScriptAction_v3(void *);

void CritterBehavior_v3(char *o)
{
    NoScriptAction_v3(o + 4);
}
