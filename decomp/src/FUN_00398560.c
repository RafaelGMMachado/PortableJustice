#include "../include/function_names.h"
asm(".extern D_003FC240, 8");
extern char D_006EC398[];
extern char D_003E5CE0[];
extern char D_003FC240[8];
extern void ForceFieldEffect_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *PlasmaForceFieldEffect_type(void)
{
    if (*(int *)D_006EC398 == 0) {
        ForceFieldEffect_type();
        __si_type_info_construct(D_006EC398, D_003E5CE0, D_003FC240);
    }
    return D_006EC398;
}
