#include "../include/function_names.h"
extern char D_006EB420[];
extern char D_003D9CE0[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Power_EffectHeal_type(void)
{
    if (*(int *)D_006EB420 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EB420, D_003D9CE0, &D_003FC0C8);
    }
    return D_006EB420;
}
