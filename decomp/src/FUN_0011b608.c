/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003B5668[];
extern void Effect_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);
extern void list_free_all(void *);
extern void FUN_001578b8(void *, int);

void EffectOnFire_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B5668;
    FUN_001a4038(*(int *)(self + 0x40));
    list_free_all(self + 0x3C);
    FUN_001578b8(self + 0xC, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
