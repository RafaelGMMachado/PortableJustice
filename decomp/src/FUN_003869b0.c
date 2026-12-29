/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC120;
extern char D_003CFFA8[];
asm(".extern D_003FC120, 4");
extern void __user_type_info_construct(void *, void *);

int *DArray_HUDMessageManager_msgItem_type(void)
{
    int *p = &D_003FC120;
    if (!*p)
        __user_type_info_construct(p, D_003CFFA8);
    return p;
}
