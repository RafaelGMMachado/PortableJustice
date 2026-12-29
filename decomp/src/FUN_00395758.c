#include "../include/function_names.h"
asm(".extern D_003FC220, 4");
extern int D_003FC220;
extern char D_003E3FA8[];
extern void __user_type_info_construct(int *, char *);

int *ITarget_type(void)
{
    int *p = &D_003FC220;
    if (*p == 0) __user_type_info_construct(p, D_003E3FA8);
    return p;
}
