#include "../include/function_names.h"
extern char D_006EB170[];
extern char D_003D48F8[];
extern char D_003FC0E8;
void IHashKey_type(void);
void __si_type_info_construct(void *, char *, void *);

void *UnicodeHashKey_type(void)
{
    if (*(int *)D_006EB170 == 0) {
        IHashKey_type();
        __si_type_info_construct(D_006EB170, D_003D48F8, &D_003FC0E8);
    }
    return D_006EB170;
}
