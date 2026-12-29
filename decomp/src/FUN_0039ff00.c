#include "../include/function_names.h"
extern char D_006ECB78[];
extern char D_003FA7E0[];
extern char D_003FC290;
void FCharacter_type(void);
void __si_type_info_construct(void *, char *, void *);

void *FText_type(void)
{
    if (*(int *)D_006ECB78 == 0) {
        FCharacter_type();
        __si_type_info_construct(D_006ECB78, D_003FA7E0, &D_003FC290);
    }
    return D_006ECB78;
}
