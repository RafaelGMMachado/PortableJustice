#include "../include/function_names.h"
asm(".extern D_003FC200, 8");
extern char D_006EBFF8[];
extern char D_003E4A48[];
extern char D_003FC200[8];
extern void ProjectileEffect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *WallGunProjectileEffect_type(void)
{
    if (*(int *)D_006EBFF8 == 0) {
        ProjectileEffect_type();
        __si_type_info_construct(D_006EBFF8, D_003E4A48, D_003FC200);
    }
    return D_006EBFF8;
}
