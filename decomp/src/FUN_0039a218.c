#include "../include/function_names.h"
extern char D_006EC5E0[];
extern char D_003E6538[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardBehavior_type(void)
{
    if (*(int *)D_006EC5E0 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EC5E0, D_003E6538, &D_003FC160);
    }
    return D_006EC5E0;
}
