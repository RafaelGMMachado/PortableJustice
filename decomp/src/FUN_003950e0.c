#include "../include/function_names.h"
extern char D_006EBED8[];
extern char D_003E3E58[];
extern char D_003FC210;
void ISlave_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummySlave_type(void)
{
    if (*(int *)D_006EBED8 == 0) {
        ISlave_type();
        __si_type_info_construct(D_006EBED8, D_003E3E58, &D_003FC210);
    }
    return D_006EBED8;
}
