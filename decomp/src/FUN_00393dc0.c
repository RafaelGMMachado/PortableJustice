#include "../include/function_names.h"
extern char D_006EBD80[];
extern char D_003E2DD8[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *EffectLightHalo_type(void)
{
    if (*(int *)D_006EBD80 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EBD80, D_003E2DD8, &D_003FC0C8);
    }
    return D_006EBD80;
}
