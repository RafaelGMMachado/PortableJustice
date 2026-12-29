/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
extern char D_003B45D0[];
extern void Effect_construct(char *, char *);

char *EffectExplodeOnDeath_construct(char *self, char *actor, int a, long b, float x, float y)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B45D0;
    *(float *)(self + 0xC) = x;
    *(float *)(self + 0x10) = y;
    *(int *)(self + 0x14) = a;
    *(long *)(self + 0x18) = b;
    return self;
}
