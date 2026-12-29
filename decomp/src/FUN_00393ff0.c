#include "../include/function_names.h"
extern char D_006EBDE0[];
extern char D_003E2F20[];
extern char D_003FC150;
void ICreature_type(void);
void __si_type_info_construct(void *, char *, void *);

void *CritterCreature_type(void)
{
    if (*(int *)D_006EBDE0 == 0) {
        ICreature_type();
        __si_type_info_construct(D_006EBDE0, D_003E2F20, &D_003FC150);
    }
    return D_006EBDE0;
}
