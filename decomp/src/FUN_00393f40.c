#include "../include/function_names.h"
extern char D_006EBDC0[];
extern char D_003E2EF0[];
extern char D_003FC208;
void IAction_type(void);
void __si_type_info_construct(void *, char *, void *);

void *NoScriptAction_type(void)
{
    if (*(int *)D_006EBDC0 == 0) {
        IAction_type();
        __si_type_info_construct(D_006EBDC0, D_003E2EF0, &D_003FC208);
    }
    return D_006EBDC0;
}
