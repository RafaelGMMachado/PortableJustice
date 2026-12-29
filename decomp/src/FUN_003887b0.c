/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC188;
extern char D_003D1B60[];
asm(".extern D_003FC188, 4");
extern void __user_type_info_construct(void *, void *);

int *IAnimation_type(void)
{
    int *p = &D_003FC188;
    if (!*p)
        __user_type_info_construct(p, D_003D1B60);
    return p;
}
