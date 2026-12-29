/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC1A0;
extern char D_003D2B30[];
asm(".extern D_003FC1A0, 4");
extern void __user_type_info_construct(void *, void *);

int *IScript_type(void)
{
    int *p = &D_003FC1A0;
    if (!*p)
        __user_type_info_construct(p, D_003D2B30);
    return p;
}
