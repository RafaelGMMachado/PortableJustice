#include "../include/function_names.h"
asm(".extern D_003FC200, 8");
extern char D_006EC070[];
extern char D_003E4B38[];
extern char D_003FC200[8];
extern void ProjectileEffect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *TBoySporeEffect_type(void)
{
    if (*(int *)D_006EC070 == 0) {
        ProjectileEffect_type();
        __si_type_info_construct(D_006EC070, D_003E4B38, D_003FC200);
    }
    return D_006EC070;
}
