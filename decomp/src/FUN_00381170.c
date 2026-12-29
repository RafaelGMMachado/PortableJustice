/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
#include "../include/function_names.h"
extern int D_003FC0C0;
asm(".extern D_003FC0C0, 4");
extern char D_003C9E28[];
extern void __user_type_info_construct(void *, char *);

int *ClothBase_type(void)
{
    int *p = &D_003FC0C0;
    if (!*p)
        __user_type_info_construct(p, D_003C9E28);
    return p;
}
