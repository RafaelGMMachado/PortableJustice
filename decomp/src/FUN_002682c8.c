/* Hypothesis: forward this+4. */
#include "../include/function_names.h"
extern void StandardAction_v4(void *, void *);

void ImmobileBehavior_v4(char *o, void *msg)
{
    StandardAction_v4(o + 4, msg);
}
