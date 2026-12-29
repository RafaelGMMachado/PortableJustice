#include "../include/function_names.h"
extern char D_006EBF08[];
extern char D_003E3E90[];
extern char D_003FC218;
void IActivityMetrics_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyActivityMetrics_type(void)
{
    if (*(int *)D_006EBF08 == 0) {
        IActivityMetrics_type();
        __si_type_info_construct(D_006EBF08, D_003E3E90, &D_003FC218);
    }
    return D_006EBF08;
}
