#include "../include/function_names.h"
extern char D_006EBD90[];
extern char D_003E2EA8[];
extern char D_003FC150;
void ICreature_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardCreature_type(void)
{
    if (*(int *)D_006EBD90 == 0) {
        ICreature_type();
        __si_type_info_construct(D_006EBD90, D_003E2EA8, &D_003FC150);
    }
    return D_006EBD90;
}
