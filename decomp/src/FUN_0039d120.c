#include "../include/function_names.h"
asm(".extern D_003FC288, 4");
extern int D_003FC288;
extern char D_003EAA58[];
extern void __user_type_info_construct(int *, char *);

int *WMLeaderStateAttack_Attack_type(void)
{
    int *p = &D_003FC288;
    if (*p == 0) __user_type_info_construct(p, D_003EAA58);
    return p;
}
