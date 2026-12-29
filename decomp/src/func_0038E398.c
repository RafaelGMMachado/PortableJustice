#include "../include/function_names.h"
extern char D_006EB380[];
extern char D_003D9BC8[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Power_EffectShockWave_type(void)
{
    if (*(int *)D_006EB380 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EB380, D_003D9BC8, &D_003FC0C8);
    }
    return D_006EB380;
}
