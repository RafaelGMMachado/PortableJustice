/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC168;
extern char D_003F7D80[];
asm(".extern D_003FC168, 4");
extern void __user_type_info_construct(void *, void *);

int *IModel_type(void)
{
    int *p = &D_003FC168;
    if (!*p)
        __user_type_info_construct(p, D_003F7D80);
    return p;
}
