/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003BEAF8[];
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void dirty_ParticleEffect_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BEAF8;
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
