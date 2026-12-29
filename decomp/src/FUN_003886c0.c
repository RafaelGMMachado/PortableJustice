/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC170;
extern char D_003D1B28[];
asm(".extern D_003FC170, 4");
extern void __user_type_info_construct(void *, void *);

int *IEffects_type(void)
{
    int *p = &D_003FC170;
    if (!*p)
        __user_type_info_construct(p, D_003D1B28);
    return p;
}
