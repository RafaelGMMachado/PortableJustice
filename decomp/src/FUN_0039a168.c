#include "../include/function_names.h"
extern char D_006EC5C0[];
extern char D_003E6500[];
extern char D_003FC208;
void IAction_type(void);
void __si_type_info_construct(void *, char *, void *);

void *AnimationOnlyAction_type(void)
{
    if (*(int *)D_006EC5C0 == 0) {
        IAction_type();
        __si_type_info_construct(D_006EC5C0, D_003E6500, &D_003FC208);
    }
    return D_006EC5C0;
}
