#include "../include/function_names.h"
extern char D_006E9D08[];
extern char D_003EBB08[];
extern char D_003FC0C0;
void ClothBase_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Cloth_PS2_type(void)
{
    if (*(int *)D_006E9D08 == 0) {
        ClothBase_type();
        __si_type_info_construct(D_006E9D08, D_003EBB08, &D_003FC0C0);
    }
    return D_006E9D08;
}
