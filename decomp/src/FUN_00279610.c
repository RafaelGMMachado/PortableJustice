#include "../include/function_names.h"
extern char D_003BE250[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

void ExperienceProp_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BE250;
    StandardModel_destroy(self + 0x60, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
