#include "../include/function_names.h"
asm(".extern D_003FC0C8, 8");
extern char D_006EA0D0[];
extern char D_003CB6C8[];
extern char D_003FC0C8[8];
extern void Effect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *EffectFootShuffle_type(void)
{
    if (*(int *)D_006EA0D0 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EA0D0, D_003CB6C8, D_003FC0C8);
    }
    return D_006EA0D0;
}
