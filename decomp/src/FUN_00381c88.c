#include "../include/function_names.h"
extern char D_006E9D18[];
extern char D_003CB0C8[];
extern char D_003FC0D8;
void ScriptFunction_type(void);
void __si_type_info_construct(void *, char *, void *);

void *ActionFunction_type(void)
{
    if (*(int *)D_006E9D18 == 0) {
        ScriptFunction_type();
        __si_type_info_construct(D_006E9D18, D_003CB0C8, &D_003FC0D8);
    }
    return D_006E9D18;
}
