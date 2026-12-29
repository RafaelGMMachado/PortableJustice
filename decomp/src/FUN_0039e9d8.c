#include "../include/function_names.h"
extern char D_006ECA30[];
extern char D_003EAF10[];
extern char D_003FC280;
void WMLeaderState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateRetreat_type(void)
{
    if (*(int *)D_006ECA30 == 0) {
        WMLeaderState_type();
        __si_type_info_construct(D_006ECA30, D_003EAF10, &D_003FC280);
    }
    return D_006ECA30;
}
