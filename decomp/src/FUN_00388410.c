/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC150;
extern char D_003D1AF8[];
asm(".extern D_003FC150, 4");
extern void __user_type_info_construct(void *, void *);

int *ICreature_type(void)
{
    int *p = &D_003FC150;
    if (!*p)
        __user_type_info_construct(p, D_003D1AF8);
    return p;
}
