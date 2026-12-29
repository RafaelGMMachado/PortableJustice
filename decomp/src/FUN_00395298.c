#include "../include/function_names.h"
extern char D_006EBF28[];
extern char D_003E3EB8[];
extern char D_003FC208;
void IAction_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyAction_type(void)
{
    if (*(int *)D_006EBF28 == 0) {
        IAction_type();
        __si_type_info_construct(D_006EBF28, D_003E3EB8, &D_003FC208);
    }
    return D_006EBF28;
}
