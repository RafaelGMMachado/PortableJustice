#include "../include/function_names.h"
extern char D_003BC288[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void ImmobileBehavior_destroy(char *, int);

extern void StandardEffects_destroy(void *, int);
extern void StandardModel_destroy(void *, int);
extern void StandardScripting_destroy(void *, int);
void TileActor_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BC288;
    StandardEffects_destroy((void *)((char *)self + 0x328), 2);
    StandardScripting_destroy((void *)((char *)self + 0x2C8), 2);
    StandardModel_destroy((void *)((char *)self + 0x298), 2);
    ImmobileBehavior_destroy(self + 0x58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
