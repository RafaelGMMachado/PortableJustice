#include "../include/function_names.h"
extern char D_006EA3F0[];
extern char D_003D2B08[];
extern char D_003FC1A0;
void IScript_type(void);
void __si_type_info_construct(void *, char *, void *);

void *ScriptDummy_type(void)
{
    if (*(int *)D_006EA3F0 == 0) {
        IScript_type();
        __si_type_info_construct(D_006EA3F0, D_003D2B08, &D_003FC1A0);
    }
    return D_006EA3F0;
}
