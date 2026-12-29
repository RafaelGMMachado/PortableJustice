#include "../include/function_names.h"
asm(".extern D_003FC268, 4");
extern int D_003FC268;
extern char D_003E9C58[];
extern void __user_type_info_construct(int *, char *);

int *GuardianState_type(void)
{
    int *p = &D_003FC268;
    if (*p == 0) __user_type_info_construct(p, D_003E9C58);
    return p;
}
