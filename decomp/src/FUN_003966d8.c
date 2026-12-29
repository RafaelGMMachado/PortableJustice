#include "../include/function_names.h"
asm(".extern D_003FC200, 8");
extern char D_006EC220[];
extern char D_003E4E18[];
extern char D_003FC200[8];
extern void ProjectileEffect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *WaterboltEffect_type(void)
{
    if (*(int *)D_006EC220 == 0) {
        ProjectileEffect_type();
        __si_type_info_construct(D_006EC220, D_003E4E18, D_003FC200);
    }
    return D_006EC220;
}
