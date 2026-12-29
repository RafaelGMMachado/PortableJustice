/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC0E8;
extern char D_003CDA78[];
asm(".extern D_003FC0E8, 4");
extern void __user_type_info_construct(void *, void *);

int *IHashKey_type(void)
{
    int *p = &D_003FC0E8;
    if (!*p)
        __user_type_info_construct(p, D_003CDA78);
    return p;
}
