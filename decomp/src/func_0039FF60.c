#include "../include/function_names.h"
extern char D_006ECB88[];
extern char D_003EF2B0[];
extern char D_003FC290;
void FCharacter_type(void);
void __si_type_info_construct(void *, char *, void *);

void *FTextField_type(void)
{
    if (*(int *)D_006ECB88 == 0) {
        FCharacter_type();
        __si_type_info_construct(D_006ECB88, D_003EF2B0, &D_003FC290);
    }
    return D_006ECB88;
}
