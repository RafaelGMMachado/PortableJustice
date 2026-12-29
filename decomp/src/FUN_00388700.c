/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC178;
extern char D_003D1B38[];
asm(".extern D_003FC178, 4");
extern void __user_type_info_construct(void *, void *);

int *IExternalForce_type(void)
{
    int *p = &D_003FC178;
    if (!*p)
        __user_type_info_construct(p, D_003D1B38);
    return p;
}
