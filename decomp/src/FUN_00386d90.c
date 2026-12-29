/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC138;
extern char D_003D1990[];
asm(".extern D_003FC138, 4");
extern void __user_type_info_construct(void *, void *);

int *MemPool_type(void)
{
    int *p = &D_003FC138;
    if (!*p)
        __user_type_info_construct(p, D_003D1990);
    return p;
}
