#include "../include/function_names.h"
extern char D_003C4ED0[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

extern void FUN_00108510(void *, int);
extern void StandardEffects_destroy(void *, int);
extern void StandardBehavior_destroy(void *, int);
void boss_Bee_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C4ED0;
    FUN_00108510((void *)((char *)self + 0x3E0), 2);
    StandardBehavior_destroy((void *)((char *)self + 0x104), 2);
    StandardEffects_destroy((void *)((char *)self + 0xF8), 2);
    StandardModel_destroy(self + 0xC8, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
