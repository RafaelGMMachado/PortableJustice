#include "../include/function_names.h"
asm(".extern D_003FC248, 4");
extern int D_003FC248;
extern char D_003E9138[];
extern void __user_type_info_construct(int *, char *);

int *StateManager_char_TheKeyState_type(void)
{
    int *p = &D_003FC248;
    if (*p == 0) __user_type_info_construct(p, D_003E9138);
    return p;
}
