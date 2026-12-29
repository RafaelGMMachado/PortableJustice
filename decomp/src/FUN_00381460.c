#include "../include/function_names.h"
extern char D_006E9CE8[];
extern char D_003CA4D0[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *EffectFireResistance_type(void)
{
    if (*(int *)D_006E9CE8 == 0) {
        Effect_type();
        __si_type_info_construct(D_006E9CE8, D_003CA4D0, &D_003FC0C8);
    }
    return D_006E9CE8;
}
