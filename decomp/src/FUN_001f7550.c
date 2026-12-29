#include "../include/function_names.h"
extern char D_003B8D38[];
extern void FUN_00108510(char *, int);
extern void StandardModel_destroy(char *, int);
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);

void Power_Flyer_destroy(char *self, int flags)
{
    *(char **)self = D_003B8D38;
    FUN_00108510(self + 0x90, 2);
    StandardModel_destroy(self + 0x60, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
