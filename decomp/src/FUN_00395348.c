#include "../include/function_names.h"
extern char D_006EBF48[];
extern char D_003E3EE0[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyBehavior_type(void)
{
    if (*(int *)D_006EBF48 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EBF48, D_003E3EE0, &D_003FC160);
    }
    return D_006EBF48;
}
