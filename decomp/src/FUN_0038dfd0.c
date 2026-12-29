#include "../include/function_names.h"
asm(".extern D_003FC1E0, 4");
extern int D_003FC1E0;
extern char D_003D8948[];
extern void __user_type_info_construct(int *, char *);

int *PlayerBot_type(void)
{
    int *p = &D_003FC1E0;
    if (*p == 0) __user_type_info_construct(p, D_003D8948);
    return p;
}
