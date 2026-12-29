/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B26B8[];
extern void Effect_construct(char *, char *);

char *EffectPortalSpawned_construct(char *self, float t, char *actor)
{
    Effect_construct(self, actor);
    *(char **)(self + 8) = D_003B26B8;
    *(float *)(self + 0xC) = 1.0f;
    *(float *)(self + 0x10) = t;
    return self;
}
