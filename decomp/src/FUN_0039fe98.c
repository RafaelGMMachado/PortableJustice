#include "../include/function_names.h"
extern char D_006ECB68[];
extern char D_003EF1E8[];
extern char D_003FC290;
void FCharacter_type(void);
void __si_type_info_construct(void *, char *, void *);

void *FSprite_type(void)
{
    if (*(int *)D_006ECB68 == 0) {
        FCharacter_type();
        __si_type_info_construct(D_006ECB68, D_003EF1E8, &D_003FC290);
    }
    return D_006ECB68;
}
