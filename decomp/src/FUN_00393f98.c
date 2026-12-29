#include "../include/function_names.h"
extern char D_006EBDD0[];
extern char D_003E2F08[];
extern char D_003FC160;
void IBehavior_type(void);
void __si_type_info_construct(void *, char *, void *);

void *CritterBehavior_type(void)
{
    if (*(int *)D_006EBDD0 == 0) {
        IBehavior_type();
        __si_type_info_construct(D_006EBDD0, D_003E2F08, &D_003FC160);
    }
    return D_006EBDD0;
}
