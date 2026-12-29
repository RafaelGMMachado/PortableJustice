#include "../include/function_names.h"
extern char D_006EC620[];
extern char D_003E65A8[];
extern char D_003FC230;
void IScripting_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardScripting_type(void)
{
    if (*(int *)D_006EC620 == 0) {
        IScripting_type();
        __si_type_info_construct(D_006EC620, D_003E65A8, &D_003FC230);
    }
    return D_006EC620;
}
