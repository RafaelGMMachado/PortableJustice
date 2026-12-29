/* Hypothesis: member destructor and forward. */
#include "../include/function_names.h"
extern void StandardEffects_v7(void *);
extern void FUN_00256c10(void *, int, int, int);

void BehaviorlessTileActor_v24(char *o)
{
    StandardEffects_v7(o + 0x1BC);
    FUN_00256c10(o, 0, 1, 1);
}
