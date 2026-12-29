#include "../include/function_names.h"
extern char D_006EC5D0[];
extern char D_003E6518[];
extern char D_003FC228;
void IBehaviorThread_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardBehaviorThread_type(void)
{
    if (*(int *)D_006EC5D0 == 0) {
        IBehaviorThread_type();
        __si_type_info_construct(D_006EC5D0, D_003E6518, &D_003FC228);
    }
    return D_006EC5D0;
}
