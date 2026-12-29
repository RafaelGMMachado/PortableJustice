#include "../include/function_names.h"
asm(".extern D_003FC250, 4");
extern int D_003FC250;
extern char D_003E9170[];
extern void __user_type_info_construct(int *, char *);

int *TheKeyState_type(void)
{
    int *p = &D_003FC250;
    if (*p == 0) __user_type_info_construct(p, D_003E9170);
    return p;
}
