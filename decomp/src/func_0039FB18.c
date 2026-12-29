#include "../include/function_names.h"
extern char D_006ECB28[];
extern char D_003ECC40[];
extern char D_003FC290;
void FCharacter_type(void);
void __si_type_info_construct(void *, char *, void *);

void *FBitmap_type(void)
{
    if (*(int *)D_006ECB28 == 0) {
        FCharacter_type();
        __si_type_info_construct(D_006ECB28, D_003ECC40, &D_003FC290);
    }
    return D_006ECB28;
}
