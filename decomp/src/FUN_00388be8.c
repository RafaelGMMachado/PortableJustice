/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC190;
extern char D_003D2290[];
asm(".extern D_003FC190, 4");
extern void __user_type_info_construct(void *, void *);

int *AutoTimer_type(void)
{
    int *p = &D_003FC190;
    if (!*p)
        __user_type_info_construct(p, D_003D2290);
    return p;
}
