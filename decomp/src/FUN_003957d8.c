#include "../include/function_names.h"
asm(".extern D_003FC230, 4");
extern int D_003FC230;
extern char D_003E4020[];
extern void __user_type_info_construct(int *, char *);

int *IScripting_type(void)
{
    int *p = &D_003FC230;
    if (*p == 0) __user_type_info_construct(p, D_003E4020);
    return p;
}
