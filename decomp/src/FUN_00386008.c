/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC108;
extern char D_003CDA08[];
asm(".extern D_003FC108, 4");
extern void __user_type_info_construct(void *, void *);

int *HashTable_CellHashKey_GadsQueryResult_type(void)
{
    int *p = &D_003FC108;
    if (!*p)
        __user_type_info_construct(p, D_003CDA08);
    return p;
}
