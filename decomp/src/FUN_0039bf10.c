#include "../include/function_names.h"
asm(".extern D_003FC270, 4");
extern int D_003FC270;
extern char D_003E9EF8[];
extern void __user_type_info_construct(int *, char *);

int *GuardianAttackState_Attack_type(void)
{
    int *p = &D_003FC270;
    if (*p == 0) __user_type_info_construct(p, D_003E9EF8);
    return p;
}
