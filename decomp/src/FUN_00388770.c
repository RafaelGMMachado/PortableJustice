/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC180;
extern char D_003D1B50[];
asm(".extern D_003FC180, 4");
extern void __user_type_info_construct(void *, void *);

int *ISteering_type(void)
{
    int *p = &D_003FC180;
    if (!*p)
        __user_type_info_construct(p, D_003D1B50);
    return p;
}
