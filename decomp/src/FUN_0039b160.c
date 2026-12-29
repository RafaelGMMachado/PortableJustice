#include "../include/function_names.h"
extern char D_006EC760[];
extern char D_003E9118[];
extern char D_003E9128[];
void StateManager_char_TheKeyState_type(void);
void *GameObject_type(void);
void __class_type_info_construct(void *, char *, char *, int);

void *boss_TheKey_type(void)
{
    if (*(int *)D_006EC760 == 0) {
        StateManager_char_TheKeyState_type();
        GameObject_type();
        __class_type_info_construct(D_006EC760, D_003E9118, D_003E9128, 2);
    }
    return D_006EC760;
}
