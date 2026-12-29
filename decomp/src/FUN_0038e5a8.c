#include "../include/function_names.h"
extern char D_006EB3E0[];
extern char D_003D9C68[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Power_EffectShapeShift_type(void)
{
    if (*(int *)D_006EB3E0 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EB3E0, D_003D9C68, &D_003FC0C8);
    }
    return D_006EB3E0;
}
