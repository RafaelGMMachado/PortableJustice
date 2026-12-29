#include "../include/function_names.h"
extern char D_003BFED8[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardEffects_destroy(char *, int);

void SecretObjectShhhhh_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BFED8;
    StandardEffects_destroy(self + 0x58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
