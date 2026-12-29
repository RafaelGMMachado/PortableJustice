#include "../include/function_names.h"
extern char D_003C53C8[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

extern void StandardExternalForce_destroy(void *, int);
extern void StandardSlave_destroy(void *, int);
extern void SimpleBehavior_destroy(void *, int);
void boss_TheKeyGrenade_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C53C8;
    StandardExternalForce_destroy((void *)((char *)self + 0x278), 2);
    SimpleBehavior_destroy((void *)((char *)self + 0xBC), 2);
    StandardSlave_destroy((void *)((char *)self + 0xA8), 2);
    StandardModel_destroy(self + 0x78, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
