/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC1A8;
extern char D_003D2E48[];
asm(".extern D_003FC1A8, 4");
extern void __user_type_info_construct(void *, void *);

int *ScriptFileHelper_type(void)
{
    int *p = &D_003FC1A8;
    if (!*p)
        __user_type_info_construct(p, D_003D2E48);
    return p;
}
