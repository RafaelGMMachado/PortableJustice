/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
#include "../include/function_names.h"
extern int D_003FC0C8;
asm(".extern D_003FC0C8, 4");
extern char D_003F7270[];
extern void __user_type_info_construct(void *, char *);

int *Effect_type(void)
{
    int *p = &D_003FC0C8;
    if (!*p)
        __user_type_info_construct(p, D_003F7270);
    return p;
}
