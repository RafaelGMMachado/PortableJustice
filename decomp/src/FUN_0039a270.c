#include "../include/function_names.h"
extern char D_006EC5F0[];
extern char D_003E6550[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SimpleBehavior_type(void)
{
    if (*(int *)D_006EC5F0 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EC5F0, D_003E6550, &D_003FC160);
    }
    return D_006EC5F0;
}
