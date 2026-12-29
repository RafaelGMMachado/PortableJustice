#include "../include/function_names.h"
extern char D_006EC600[];
extern char D_003E6568[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *AnimationOnlyBehavior_type(void)
{
    if (*(int *)D_006EC600 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EC600, D_003E6568, &D_003FC160);
    }
    return D_006EC600;
}
