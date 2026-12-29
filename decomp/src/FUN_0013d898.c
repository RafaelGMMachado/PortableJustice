/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B2040[];
extern void Effect_construct(char *, char *);

char *EffectRoundConsoleScreen_construct(char *self, char *actor, int value)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B2040;
    *(int *)(self + 0xC) = value;
    return self;
}
