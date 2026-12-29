#include "../include/function_names.h"
asm(".extern D_003FC258, 8");
extern char D_006EC820[];
extern char D_003E99E8[];
extern char D_003FC258[8];
extern void TheKeyStateAttack_Attack_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *TheKeyStateAttack_SpinAttack_type(void)
{
    if (*(int *)D_006EC820 == 0) {
        TheKeyStateAttack_Attack_type();
        __si_type_info_construct(D_006EC820, D_003E99E8, D_003FC258);
    }
    return D_006EC820;
}
