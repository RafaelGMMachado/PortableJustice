#include "../include/function_names.h"
asm(".extern D_003FC270, 8");
extern char D_006EC880[];
extern char D_003E9F68[];
extern char D_003FC270[8];
extern void GuardianAttackState_Attack_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *GuardianAttackState_LauncherAttack_type(void)
{
    if (*(int *)D_006EC880 == 0) {
        GuardianAttackState_Attack_type();
        __si_type_info_construct(D_006EC880, D_003E9F68, D_003FC270);
    }
    return D_006EC880;
}
