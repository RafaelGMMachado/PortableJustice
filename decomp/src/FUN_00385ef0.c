#include "../include/function_names.h"
extern char D_006EA318[];
extern char D_003CD9A0[];
extern char D_003FC0E8;
void IHashKey_type(void);
void __si_type_info_construct(void *, char *, void *);

void *CellHashKey_type(void)
{
    if (*(int *)D_006EA318 == 0) {
        IHashKey_type();
        __si_type_info_construct(D_006EA318, D_003CD9A0, &D_003FC0E8);
    }
    return D_006EA318;
}
