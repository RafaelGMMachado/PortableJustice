#include "../include/function_names.h"
extern char D_006EBF18[];
extern char D_003E3EA8[];
extern char D_003FC220;
void ITarget_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyTarget_type(void)
{
    if (*(int *)D_006EBF18 == 0) {
        ITarget_type();
        __si_type_info_construct(D_006EBF18, D_003E3EA8, &D_003FC220);
    }
    return D_006EBF18;
}
