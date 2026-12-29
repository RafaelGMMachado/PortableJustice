#include "../include/function_names.h"
asm(".extern D_003FC200, 8");
extern char D_006EC110[];
extern char D_003E4C38[];
extern char D_003FC200[8];
extern void ProjectileEffect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *RobotBlastRedProjectileEffect_type(void)
{
    if (*(int *)D_006EC110 == 0) {
        ProjectileEffect_type();
        __si_type_info_construct(D_006EC110, D_003E4C38, D_003FC200);
    }
    return D_006EC110;
}
