#include "../include/function_names.h"
extern char D_006EC850[];
extern char D_003E9BE0[];
extern char D_003E9BF8[];
void StateManager_char_GuardianState_type(void);
void *GameObject_type(void);
void __class_type_info_construct(void *, char *, char *, int);

void *boss_Guardian_type(void)
{
    if (*(int *)D_006EC850 == 0) {
        StateManager_char_GuardianState_type();
        GameObject_type();
        __class_type_info_construct(D_006EC850, D_003E9BE0, D_003E9BF8, 2);
    }
    return D_006EC850;
}
