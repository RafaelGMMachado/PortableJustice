#include "../include/function_names.h"
extern char D_006EBDA0[];
extern char D_003E2EC0[];
extern char D_003FC150;
void ICreature_type(void);
void __si_type_info_construct(void *, char *, void *);

void *HitPointOnlyCreature_type(void)
{
    if (*(int *)D_006EBDA0 == 0) {
        ICreature_type();
        __si_type_info_construct(D_006EBDA0, D_003E2EC0, &D_003FC150);
    }
    return D_006EBDA0;
}
