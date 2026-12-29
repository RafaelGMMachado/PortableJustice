#include "../include/function_names.h"
extern char D_006ECA20[];
extern char D_003EAED8[];
extern char D_003FC280;
void WMLeaderState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateMove_type(void)
{
    if (*(int *)D_006ECA20 == 0) {
        WMLeaderState_type();
        __si_type_info_construct(D_006ECA20, D_003EAED8, &D_003FC280);
    }
    return D_006ECA20;
}
