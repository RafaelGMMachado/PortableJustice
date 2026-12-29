#include "../include/function_names.h"
extern char D_006EA3E0[];
extern char D_003D2AF8[];
extern char D_003FC1A0;
void IScript_type(void);
void __si_type_info_construct(void *, char *, void *);

void *ScriptFile_type(void)
{
    if (*(int *)D_006EA3E0 == 0) {
        IScript_type();
        __si_type_info_construct(D_006EA3E0, D_003D2AF8, &D_003FC1A0);
    }
    return D_006EA3E0;
}
