#include "../include/function_names.h"
asm(".extern D_003FC218, 4");
extern int D_003FC218;
extern char D_003E3F90[];
extern void __user_type_info_construct(int *, char *);

int *IActivityMetrics_type(void)
{
    int *p = &D_003FC218;
    if (*p == 0) __user_type_info_construct(p, D_003E3F90);
    return p;
}
