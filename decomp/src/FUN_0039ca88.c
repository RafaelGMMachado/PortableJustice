#include "../include/function_names.h"
extern char D_006EC960[];
extern char D_003EA8B8[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *boss_EffectSuperNova_type(void)
{
    if (*(int *)D_006EC960 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EC960, D_003EA8B8, &D_003FC0C8);
    }
    return D_006EC960;
}
