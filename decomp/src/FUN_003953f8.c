#include "../include/function_names.h"
extern char D_006EBF68[];
extern char D_003E3F08[];
extern char D_003FC168;
void IModel_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyModel_type(void)
{
    if (*(int *)D_006EBF68 == 0) {
        IModel_type();
        __si_type_info_construct(D_006EBF68, D_003E3F08, &D_003FC168);
    }
    return D_006EBF68;
}
