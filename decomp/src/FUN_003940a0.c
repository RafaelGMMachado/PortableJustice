#include "../include/function_names.h"
extern char D_006EBE00[];
extern char D_003E2F48[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *ImmobileBehavior_type(void)
{
    if (*(int *)D_006EBE00 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EBE00, D_003E2F48, &D_003FC160);
    }
    return D_006EBE00;
}
