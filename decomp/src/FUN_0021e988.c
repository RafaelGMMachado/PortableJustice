/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003BA040[];
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);
extern void FUN_001730e0(void *, int);

void MagicFire_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BA040;
    list_free_all(self + 0xB8);
    FUN_001730e0(self + 0x7C, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
