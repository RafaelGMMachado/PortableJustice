/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B2C78[];
extern void Effect_construct(char *, char *);

char *EffectBlink_construct(char *self, char *actor, int a, int b)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B2C78;
    *(int *)(self + 0xC) = a;
    *(int *)(self + 0x10) = b;
    *(int *)(self + 0x14) = 0;
    return self;
}
