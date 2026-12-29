#include "../include/function_names.h"
extern char D_006EB3D0[];
extern char D_003D9C50[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Power_EffectGLDome_type(void)
{
    if (*(int *)D_006EB3D0 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EB3D0, D_003D9C50, &D_003FC0C8);
    }
    return D_006EB3D0;
}
