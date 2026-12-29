#include "../include/function_names.h"
asm(".extern D_003FC278, 4");
extern int D_003FC278;
extern char D_003EA588[];
extern void __user_type_info_construct(int *, char *);

int *StateManager_char_WMLeaderState_type(void)
{
    int *p = &D_003FC278;
    if (*p == 0) __user_type_info_construct(p, D_003EA588);
    return p;
}
