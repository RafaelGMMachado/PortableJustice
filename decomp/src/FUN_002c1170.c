#include "../include/function_names.h"
extern char D_003C37E0[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardModel_destroy(char *, int);

extern void StandardEffects_destroy(void *, int);
extern void StandardSlave_destroy(void *, int);
extern void StandardExternalForce_destroy(void *, int);
void Swingable_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C37E0;
    StandardEffects_destroy((void *)((char *)self + 0xC0), 2);
    StandardExternalForce_destroy((void *)((char *)self + 0x9C), 2);
    StandardSlave_destroy((void *)((char *)self + 0x88), 2);
    StandardModel_destroy(self + 0x58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
