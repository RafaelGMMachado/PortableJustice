#include "../include/function_names.h"
extern char D_006EC5B0[];
extern char D_003E64E8[];
extern char D_003FC208;
void IAction_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardAction_type(void)
{
    if (*(int *)D_006EC5B0 == 0) {
        IAction_type();
        __si_type_info_construct(D_006EC5B0, D_003E64E8, &D_003FC208);
    }
    return D_006EC5B0;
}
