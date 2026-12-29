#include "../include/function_names.h"
extern char D_006EBF58[];
extern char D_003E3EF0[];
extern char D_003FC230;
void IScripting_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyScripting_type(void)
{
    if (*(int *)D_006EBF58 == 0) {
        IScripting_type();
        __si_type_info_construct(D_006EBF58, D_003E3EF0, &D_003FC230);
    }
    return D_006EBF58;
}
