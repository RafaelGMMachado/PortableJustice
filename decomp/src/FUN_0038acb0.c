/* Lazy singleton accessor: initialise the object on first use. */
#include "../include/function_names.h"
extern int D_003FC1B8;
extern char D_003F7F70[];
asm(".extern D_003FC1B8, 4");
extern void __user_type_info_construct(void *, void *);

int *Spell_type(void)
{
    int *p = &D_003FC1B8;
    if (!*p)
        __user_type_info_construct(p, D_003F7F70);
    return p;
}
