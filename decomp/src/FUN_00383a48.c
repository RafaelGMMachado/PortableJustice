#include "../include/function_names.h"
extern char D_003B4C48[];
extern void Effect_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

void EffectDropIceChunk_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B4C48;
    StandardModel_destroy(self + 0x10, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
