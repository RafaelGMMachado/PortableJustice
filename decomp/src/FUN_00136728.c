/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B3028[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001578b8(void *, int);

void EffectFlyingInertia_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B3028;
    FUN_001578b8(self + 0x24, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
