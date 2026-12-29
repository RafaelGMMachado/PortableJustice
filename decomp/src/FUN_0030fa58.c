#include "../include/function_names.h"
extern char D_003C6AF0[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardExternalForce_destroy(char *, int);

extern void StandardEffects_destroy(void *, int);
extern void StandardModel_destroy(void *, int);
extern void StandardEffects_destroy(void *, int);
extern void SimpleBehavior_destroy(void *, int);
extern void list_free_all(void *);
void boss_HOJGun_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C6AF0;
    
    StandardEffects_destroy((void *)((char *)self + 0x2C8), 2);
    StandardModel_destroy((void *)((char *)self + 0x298), 2);
    StandardExternalForce_destroy(self + 0x27C, 2);
    SimpleBehavior_destroy((void *)(self + 0xC0), 2);
    list_free_all((void *)((char *)self + 0x60));
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
