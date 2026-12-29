#include "../include/function_names.h"
extern char D_003BC118[];
extern void GameObject_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void AnimationOnlyBehavior_destroy(char *, int);

extern void StandardEffects_destroy(void *, int);
extern void StandardModel_destroy(void *, int);
void BehaviorlessTileActor_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003BC118;
    StandardEffects_destroy((void *)((char *)self + 0x1BC), 2);
    StandardModel_destroy((void *)((char *)self + 0x180), 2);
    AnimationOnlyBehavior_destroy(self + 0x58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
