#include "../include/function_names.h"
extern char D_006E9D28[];
extern char D_003CB0E0[];
extern char D_003FC0D8;
void ScriptFunction_type(void);
void __si_type_info_construct(void *, char *, void *);

void *BehaviorFunction_type(void)
{
    if (*(int *)D_006E9D28 == 0) {
        ScriptFunction_type();
        __si_type_info_construct(D_006E9D28, D_003CB0E0, &D_003FC0D8);
    }
    return D_006E9D28;
}
