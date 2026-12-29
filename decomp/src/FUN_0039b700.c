#include "../include/function_names.h"
asm(".extern D_003FC258, 4");
extern int D_003FC258;
extern char D_003E9928[];
extern void __user_type_info_construct(int *, char *);

int *TheKeyStateAttack_Attack_type(void)
{
    int *p = &D_003FC258;
    if (*p == 0) __user_type_info_construct(p, D_003E9928);
    return p;
}
