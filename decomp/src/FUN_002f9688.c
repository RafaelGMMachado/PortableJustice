#include "../include/function_names.h"
extern char D_003C4D60[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001a5b18(char *, int);

void boss_Reticle_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C4D60;
    FUN_001a5b18(self + 0x74, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
