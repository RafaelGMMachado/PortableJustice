#include "../include/function_names.h"
extern char D_006EC8E0[];
extern char D_003EA1E8[];
extern char D_003FC268;
void GuardianState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *GuardianPivotState_type(void)
{
    if (*(int *)D_006EC8E0 == 0) {
        GuardianState_type();
        __si_type_info_construct(D_006EC8E0, D_003EA1E8, &D_003FC268);
    }
    return D_006EC8E0;
}
