#include "../include/function_names.h"
asm(".extern D_003FC228, 4");
extern int D_003FC228;
extern char D_003E3FF8[];
extern void __user_type_info_construct(int *, char *);

int *IBehaviorThread_type(void)
{
    int *p = &D_003FC228;
    if (*p == 0) __user_type_info_construct(p, D_003E3FF8);
    return p;
}
