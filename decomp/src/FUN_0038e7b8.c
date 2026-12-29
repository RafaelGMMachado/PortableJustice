#include "../include/function_names.h"
extern char D_006EB440[];
extern char D_003D9D18[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Power_EffectMirrorImage_type(void)
{
    if (*(int *)D_006EB440 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EB440, D_003D9D18, &D_003FC0C8);
    }
    return D_006EB440;
}
