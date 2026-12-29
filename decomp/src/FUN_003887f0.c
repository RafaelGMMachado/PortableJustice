#include "../include/function_names.h"
extern char D_006E9C88[];
extern char D_003D1D10[];
extern char D_003FC158;
void IBody_type(void);
void __si_type_info_construct(void *, char *, void *);

void *GameObject_type(void)
{
    if (*(int *)D_006E9C88 == 0) {
        IBody_type();
        __si_type_info_construct(D_006E9C88, D_003D1D10, &D_003FC158);
    }
    return D_006E9C88;
}
