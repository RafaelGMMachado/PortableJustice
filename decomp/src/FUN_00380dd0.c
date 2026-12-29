/* Singleton accessor: constructs the %gp_rel object on first use (gp-extern-first). */
#include "../include/function_names.h"
extern int D_003FC0B0;
asm(".extern D_003FC0B0, 4");
extern char D_003C9750[];
extern void __user_type_info_construct(void *, char *);

int *LevelScriptFunction_type(void)
{
    int *p = &D_003FC0B0;
    if (!*p)
        __user_type_info_construct(p, D_003C9750);
    return p;
}
