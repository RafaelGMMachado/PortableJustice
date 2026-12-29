/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B1BF0[];
extern void Effect_construct(char *, char *);

char *EffectImmunities_construct(char *self, char *actor, int value)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B1BF0;
    *(int *)(self + 0xC) = value;
    return self;
}
