/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B43A8[];
extern void Effect_construct(char *, char *);

char *EffectTeleport_construct(char *self, char *actor)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B43A8;
    *(int *)(self + 0xC) = 60;
    *(int *)(self + 0x10) = 0;
    *(int *)(self + 0x14) = 0;
    return self;
}
