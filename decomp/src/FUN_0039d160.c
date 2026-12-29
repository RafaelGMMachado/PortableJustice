#include "../include/function_names.h"
asm(".extern D_003FC288, 8");
extern char D_006EC970[];
extern char D_003EAA78[];
extern char D_003FC288[8];
extern void WMLeaderStateAttack_Attack_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateAttack_EyeBeamAttack_type(void)
{
    if (*(int *)D_006EC970 == 0) {
        WMLeaderStateAttack_Attack_type();
        __si_type_info_construct(D_006EC970, D_003EAA78, D_003FC288);
    }
    return D_006EC970;
}
