#include "../include/function_names.h"
asm(".extern D_003FC210, 4");
extern int D_003FC210;
extern char D_003F9778[];
extern void __user_type_info_construct(int *, char *);

int *ISlave_type(void)
{
    int *p = &D_003FC210;
    if (*p == 0) __user_type_info_construct(p, D_003F9778);
    return p;
}
