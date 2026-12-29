/* Hypothesis: forward this+4. */
#include "../include/function_names.h"
extern void NoScriptAction_v4(void *);

void CritterBehavior_v4(char *o)
{
    NoScriptAction_v4(o + 4);
}
