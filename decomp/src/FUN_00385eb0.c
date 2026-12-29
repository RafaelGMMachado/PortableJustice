/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC0E0;
extern char D_003CD990[];
asm(".extern D_003FC0E0, 4");
extern void __user_type_info_construct(void *, void *);

int *GadsManager_type(void)
{
    int *p = &D_003FC0E0;
    if (!*p)
        __user_type_info_construct(p, D_003CD990);
    return p;
}
