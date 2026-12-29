/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC128;
extern char D_003CFFD0[];
asm(".extern D_003FC128, 4");
extern void __user_type_info_construct(void *, void *);

int *HUDMessageManager_type(void)
{
    int *p = &D_003FC128;
    if (!*p)
        __user_type_info_construct(p, D_003CFFD0);
    return p;
}
