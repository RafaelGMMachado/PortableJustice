#include "../include/function_names.h"
asm(".extern D_003FC1E8, 4");
extern int D_003FC1E8;
extern char D_003D9590[];
extern void __user_type_info_construct(int *, char *);

int *PowerData_type(void)
{
    int *p = &D_003FC1E8;
    if (*p == 0) __user_type_info_construct(p, D_003D9590);
    return p;
}
