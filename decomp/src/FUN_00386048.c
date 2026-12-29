/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC110;
extern char D_003CDA38[];
asm(".extern D_003FC110, 4");
extern void __user_type_info_construct(void *, void *);

int *DArray_GadsManagerImpl_LoadData_type(void)
{
    int *p = &D_003FC110;
    if (!*p)
        __user_type_info_construct(p, D_003CDA38);
    return p;
}
