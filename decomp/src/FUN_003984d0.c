#include "../include/function_names.h"
asm(".extern D_003FC240, 4");
extern int D_003FC240;
extern char D_003E5CB0[];
extern void __user_type_info_construct(int *, char *);

int *ForceFieldEffect_type(void)
{
    int *p = &D_003FC240;
    if (*p == 0) __user_type_info_construct(p, D_003E5CB0);
    return p;
}
