#include "../include/function_names.h"
extern char D_006EBF88[];
extern char D_003E3F28[];
extern char D_003FC170;
void IEffects_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyEffects_type(void)
{
    if (*(int *)D_006EBF88 == 0) {
        IEffects_type();
        __si_type_info_construct(D_006EBF88, D_003E3F28, &D_003FC170);
    }
    return D_006EBF88;
}
