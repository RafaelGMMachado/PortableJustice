/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC0F8;
extern char D_003CD9D0[];
asm(".extern D_003FC0F8, 4");
extern void __user_type_info_construct(void *, void *);

int *DArray_GadsQueryResult_type(void)
{
    int *p = &D_003FC0F8;
    if (!*p)
        __user_type_info_construct(p, D_003CD9D0);
    return p;
}
