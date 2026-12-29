/* Hypothesis: member destructor and forward. */
#include "../include/function_names.h"
extern void StandardEffects_v7(void *);
extern void FUN_002586b8(void *, int, int);

void CritterActor_v24(char *o)
{
    StandardEffects_v7(o + 0x2B0);
    FUN_002586b8(o, 1, 1);
}
