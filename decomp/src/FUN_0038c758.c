/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC1C8;
extern char D_003D4910[];
asm(".extern D_003FC1C8, 4");
extern void __user_type_info_construct(void *, void *);

int *HashTable_AnsiHashKey_SharedString_type(void)
{
    int *p = &D_003FC1C8;
    if (!*p)
        __user_type_info_construct(p, D_003D4910);
    return p;
}
