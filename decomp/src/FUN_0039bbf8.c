#include "../include/function_names.h"
asm(".extern D_003FC260, 4");
extern int D_003FC260;
extern char D_003E9C20[];
extern void __user_type_info_construct(int *, char *);

int *StateManager_char_GuardianState_type(void)
{
    int *p = &D_003FC260;
    if (*p == 0) __user_type_info_construct(p, D_003E9C20);
    return p;
}
