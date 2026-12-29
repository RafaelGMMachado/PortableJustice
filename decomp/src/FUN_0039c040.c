#include "../include/function_names.h"
asm(".extern D_003FC270, 8");
extern char D_006EC890[];
extern char D_003E9F90[];
extern char D_003FC270[8];
extern void GuardianAttackState_Attack_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *GuardianAttackState_HomingAttack_type(void)
{
    if (*(int *)D_006EC890 == 0) {
        GuardianAttackState_Attack_type();
        __si_type_info_construct(D_006EC890, D_003E9F90, D_003FC270);
    }
    return D_006EC890;
}
