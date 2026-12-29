#include "../include/function_names.h"
extern char D_006EC9F0[];
extern char D_003EACA0[];
extern char D_003FC280;
void WMLeaderState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateDeath_type(void)
{
    if (*(int *)D_006EC9F0 == 0) {
        WMLeaderState_type();
        __si_type_info_construct(D_006EC9F0, D_003EACA0, &D_003FC280);
    }
    return D_006EC9F0;
}
