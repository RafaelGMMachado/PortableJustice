#include "../include/function_names.h"
extern char D_006EC550[];
extern char D_003E6458[];
extern char D_003FC178;
void IExternalForce_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardExternalForce_type(void)
{
    if (*(int *)D_006EC550 == 0) {
        IExternalForce_type();
        __si_type_info_construct(D_006EC550, D_003E6458, &D_003FC178);
    }
    return D_006EC550;
}
