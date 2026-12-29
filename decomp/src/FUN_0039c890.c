#include "../include/function_names.h"
asm(".extern D_003FC280, 4");
extern int D_003FC280;
extern char D_003EA5C0[];
extern void __user_type_info_construct(int *, char *);

int *WMLeaderState_type(void)
{
    int *p = &D_003FC280;
    if (*p == 0) __user_type_info_construct(p, D_003EA5C0);
    return p;
}
