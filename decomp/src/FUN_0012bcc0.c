/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B55B0[];
extern void Effect_construct(char *, char *);

char *EffectTakeExtraFireDamage_construct(char *self, float a, char *actor)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B55B0;
    *(float *)(self + 0xC) = a;
    return self;
}
