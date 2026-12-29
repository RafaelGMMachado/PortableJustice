#include "../include/function_names.h"
extern char D_006EC610[];
extern char D_003E6580[];
extern char D_003FC168;
void IModel_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardModel_type(void)
{
    if (*(int *)D_006EC610 == 0) {
        IModel_type();
        __si_type_info_construct(D_006EC610, D_003E6580, &D_003FC168);
    }
    return D_006EC610;
}
