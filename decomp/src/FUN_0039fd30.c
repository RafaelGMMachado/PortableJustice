#include "../include/function_names.h"
extern char D_006ECB48[];
extern char D_003FA108[];
extern char D_003FC290;
void FCharacter_type(void);
void __si_type_info_construct(void *, char *, void *);

void *FMorph_type(void)
{
    if (*(int *)D_006ECB48 == 0) {
        FCharacter_type();
        __si_type_info_construct(D_006ECB48, D_003FA108, &D_003FC290);
    }
    return D_006ECB48;
}
