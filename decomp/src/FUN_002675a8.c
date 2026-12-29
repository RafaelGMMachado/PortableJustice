#include "../include/function_names.h"
extern char D_003BC478[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardExternalForce_destroy(char *, int);

extern void StandardEffects_destroy(void *, int);
extern void CritterBehavior_destroy(void *, int);
extern void StandardScripting_destroy(void *, int);
extern void StandardModel_destroy(void *, int);
void CritterActor_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BC478;
    StandardEffects_destroy((void *)((char *)self + 0x2B0), 2);
    StandardScripting_destroy((void *)((char *)self + 0x268), 2);
    StandardModel_destroy((void *)((char *)self + 0x238), 2);
    CritterBehavior_destroy((void *)((char *)self + 0x70), 2);
    StandardExternalForce_destroy(self + 0x58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
