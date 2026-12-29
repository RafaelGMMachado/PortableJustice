#include "../include/function_names.h"
extern char D_003B8268[];
extern void Effect_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void Power_GlowOscillator_destroy(char *, int);

void Power_EffectSwapPlayer_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B8268;
    Power_GlowOscillator_destroy(self + 0x38, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
