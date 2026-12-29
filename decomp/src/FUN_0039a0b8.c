#include "../include/function_names.h"
extern char D_006EC5A0[];
extern char D_003E64D0[];
extern char D_003FC220;
void ITarget_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardTarget_type(void)
{
    if (*(int *)D_006EC5A0 == 0) {
        ITarget_type();
        __si_type_info_construct(D_006EC5A0, D_003E64D0, &D_003FC220);
    }
    return D_006EC5A0;
}
