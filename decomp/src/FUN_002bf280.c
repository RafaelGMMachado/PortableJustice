#include "../include/function_names.h"
extern char D_003C3138[];
extern void StandardAnimation_destroy(char *, int);
extern void FUN_0017c7e8(char *);

extern void AnimationOnlyAction_destroy(void *, int);
void AnimationOnlyBehavior_destroy(char *self, int flags)
{
    *(char **)self = D_003C3138;
    AnimationOnlyAction_destroy((void *)((char *)self + 0x120), 2);
    StandardAnimation_destroy(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
