#include "../include/function_names.h"
extern char D_006EBEC8[];
extern char D_003E3E40[];
extern char D_003FC178;
void IExternalForce_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyExternalForce_type(void)
{
    if (*(int *)D_006EBEC8 == 0) {
        IExternalForce_type();
        __si_type_info_construct(D_006EBEC8, D_003E3E40, &D_003FC178);
    }
    return D_006EBEC8;
}
