#include "../include/function_names.h"
extern char D_003C2F80[];
extern void IEffects_construct_00395600(char *);

char *StandardEffects_construct_002bf958(char *o)
{
    IEffects_construct_00395600(o);
    *(char **)o = D_003C2F80;
    *(float *)(o + 8) = 1.0f;
    *(int *)(o + 4) = 0;
    return o;
}
