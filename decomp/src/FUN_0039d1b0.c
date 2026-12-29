#include "../include/function_names.h"
asm(".extern D_003FC288, 8");
extern char D_006EC980[];
extern char D_003EAAA0[];
extern char D_003FC288[8];
extern void WMLeaderStateAttack_Attack_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *WMLeaderStateAttack_TailFlickAttack_type(void)
{
    if (*(int *)D_006EC980 == 0) {
        WMLeaderStateAttack_Attack_type();
        __si_type_info_construct(D_006EC980, D_003EAAA0, D_003FC288);
    }
    return D_006EC980;
}
