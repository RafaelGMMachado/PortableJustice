#include "../include/function_names.h"
extern char D_006ECA00[];
extern char D_003EACD8[];
extern char D_003FC280;
void WMLeaderState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateHeal_type(void)
{
    if (*(int *)D_006ECA00 == 0) {
        WMLeaderState_type();
        __si_type_info_construct(D_006ECA00, D_003EACD8, &D_003FC280);
    }
    return D_006ECA00;
}
