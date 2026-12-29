#include "../include/function_names.h"
extern char D_006ECA40[];
extern char D_003EB068[];
extern char D_003FC280;
void WMLeaderState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateShocked_type(void)
{
    if (*(int *)D_006ECA40 == 0) {
        WMLeaderState_type();
        __si_type_info_construct(D_006ECA40, D_003EB068, &D_003FC280);
    }
    return D_006ECA40;
}
