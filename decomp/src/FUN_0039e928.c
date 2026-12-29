#include "../include/function_names.h"
extern char D_006ECA10[];
extern char D_003EADB0[];
extern char D_003FC280;
void WMLeaderState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateIdle_type(void)
{
    if (*(int *)D_006ECA10 == 0) {
        WMLeaderState_type();
        __si_type_info_construct(D_006ECA10, D_003EADB0, &D_003FC280);
    }
    return D_006ECA10;
}
