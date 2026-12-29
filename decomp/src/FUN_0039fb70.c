#include "../include/function_names.h"
extern char D_006ECB38[];
extern char D_003ECC60[];
extern char D_003FC290;
void FCharacter_type(void);
void __si_type_info_construct(void *, char *, void *);

void *FButton_type(void)
{
    if (*(int *)D_006ECB38 == 0) {
        FCharacter_type();
        __si_type_info_construct(D_006ECB38, D_003ECC60, &D_003FC290);
    }
    return D_006ECB38;
}
