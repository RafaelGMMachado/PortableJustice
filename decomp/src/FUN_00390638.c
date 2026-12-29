#include "../include/function_names.h"
asm(".extern D_003FC200, 4");
extern int D_003FC200;
extern char D_003DCDD8[];
extern void __user_type_info_construct(int *, char *);

int *ProjectileEffect_type(void)
{
    int *p = &D_003FC200;
    if (*p == 0) __user_type_info_construct(p, D_003DCDD8);
    return p;
}
