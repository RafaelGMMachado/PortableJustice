/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B42F0[];
extern void Effect_construct(char *, char *);
extern int D_003F736C;

char *EffectPowerUp_construct(char *self, char *actor, int a)
{
    int t;
    Effect_construct(self, actor);
    t = (int)D_003B42F0;
    *(int *)(self + 8) = t;
    t = D_003F736C;
    *(int *)(self + 0xC) = t;
    *(int *)(self + 0x10) = a;
    return self;
}
