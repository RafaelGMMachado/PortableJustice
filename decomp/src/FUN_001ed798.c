#include "../include/function_names.h"
#include "../include/common.h"
extern char D_003B86C0[];
extern void Effect_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern u64 actor_get_flags(int);
#ifdef __mips__
extern void FUN_00188fd0(int, u64);
#else
extern void FUN_00188fd0(int, s64);
#endif
extern void LightEffect_v21(char *, int);

void Power_EffectGLHammer_destroy(char *self, int flags)
{
    *(char **)(self + 8) = D_003B86C0;
    FUN_00188fd0(*(int *)(self + 0xC), actor_get_flags(*(int *)(self + 0xC)) & ~((u64)0x20000000));
    LightEffect_v21(self + 0x90, 2);
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
