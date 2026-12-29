#include "../include/function_names.h"
extern char D_006EC9E0[];
extern char D_003EAB88[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *EffectLaserVision_type(void)
{
    if (*(int *)D_006EC9E0 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EC9E0, D_003EAB88, &D_003FC0C8);
    }
    return D_006EC9E0;
}
