/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B2BC0[];
extern void Effect_construct(char *, char *);

char *EffectScale_construct(char *self, char *actor, int a, int b, float x, float y)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B2BC0;
    *(float *)(self + 0xC) = x;
    *(float *)(self + 0x10) = y;
    *(int *)(self + 0x14) = a;
    *(int *)(self + 0x18) = 0;
    *(int *)(self + 0x1C) = b;
    return self;
}
