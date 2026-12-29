/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC130;
extern char D_003D0180[];
asm(".extern D_003FC130, 4");
extern void __user_type_info_construct(void *, void *);

int *ThreadSystem_LevelScriptFunction_22_type(void)
{
    int *p = &D_003FC130;
    if (!*p)
        __user_type_info_construct(p, D_003D0180);
    return p;
}
