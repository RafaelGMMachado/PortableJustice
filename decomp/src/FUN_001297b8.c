/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B47F8[];
extern void Effect_construct(char *, char *);

char *EffectRunThruData_construct(char *self, char *actor, int a, int b, int c, int d)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B47F8;
    *(int *)(self + 0xC) = a;
    *(int *)(self + 0x10) = b;
    *(int *)(self + 0x14) = c;
    *(int *)(self + 0x18) = 0;
    *(int *)(self + 0x1C) = d;
    return self;
}
