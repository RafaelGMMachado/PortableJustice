#include "../include/function_names.h"
extern char D_006EC8A0[];
extern char D_003E9FB8[];
extern char D_003FC268;
void GuardianState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *GuardianAttackState_type(void)
{
    if (*(int *)D_006EC8A0 == 0) {
        GuardianState_type();
        __si_type_info_construct(D_006EC8A0, D_003E9FB8, &D_003FC268);
    }
    return D_006EC8A0;
}
