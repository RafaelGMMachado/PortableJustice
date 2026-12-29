#include "../include/function_names.h"
extern char D_006EC910[];
extern char D_003EA560[];
extern char D_003EA578[];
void StateManager_char_WMLeaderState_type(void);
void *GameObject_type(void);
void __class_type_info_construct(void *, char *, char *, int);

void *boss_WMLeader_type(void)
{
    if (*(int *)D_006EC910 == 0) {
        StateManager_char_WMLeaderState_type();
        GameObject_type();
        __class_type_info_construct(D_006EC910, D_003EA560, D_003EA578, 2);
    }
    return D_006EC910;
}
