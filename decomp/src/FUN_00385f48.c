/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC0F0;
extern char D_003CD9B0[];
asm(".extern D_003FC0F0, 4");
extern void __user_type_info_construct(void *, void *);

int *DArray_SharedString_type(void)
{
    int *p = &D_003FC0F0;
    if (!*p)
        __user_type_info_construct(p, D_003CD9B0);
    return p;
}
