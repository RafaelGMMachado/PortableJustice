#include "../include/function_names.h"
extern char D_006EC590[];
extern char D_003E64B0[];
extern char D_003FC218;
void IActivityMetrics_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardActivityMetrics_type(void)
{
    if (*(int *)D_006EC590 == 0) {
        IActivityMetrics_type();
        __si_type_info_construct(D_006EC590, D_003E64B0, &D_003FC218);
    }
    return D_006EC590;
}
