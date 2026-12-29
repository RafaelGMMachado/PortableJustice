/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC158;
extern char D_003F7D78[];
asm(".extern D_003FC158, 4");
extern void __user_type_info_construct(void *, void *);

int *IBody_type(void)
{
    int *p = &D_003FC158;
    if (!*p)
        __user_type_info_construct(p, D_003F7D78);
    return p;
}
