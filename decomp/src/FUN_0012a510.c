/* g++ 2.95 constructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B4688[];
extern void Effect_construct(char *, char *);

char *EffectMiniFusionBall_construct(char *self, float a, float b, float c, float d, char *actor)
{
    Effect_construct(self, actor);
    *(char * *)(self + 8) = D_003B4688;
    *(float *)(self + 0xC) = a;
    *(float *)(self + 0x10) = b;
    *(float *)(self + 0x14) = c;
    *(float *)(self + 0x18) = d;
    return self;
}
