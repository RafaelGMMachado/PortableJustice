#include "../include/function_names.h"
asm(".extern D_003FC0C8, 8");
extern char D_006E9FF0[];
extern char D_003CB528[];
extern char D_003FC0C8[8];
extern void Effect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *EffectBlock_type(void)
{
    if (*(int *)D_006E9FF0 == 0) {
        Effect_type();
        __si_type_info_construct(D_006E9FF0, D_003CB528, D_003FC0C8);
    }
    return D_006E9FF0;
}
