#include "../include/function_names.h"
extern char D_006EB2C0[];
extern char D_003D8660[];
extern char D_003FC140;
void PlayerState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *PlayerStateLiftObject_type(void)
{
    if (*(int *)D_006EB2C0 == 0) {
        PlayerState_type();
        __si_type_info_construct(D_006EB2C0, D_003D8660, &D_003FC140);
    }
    return D_006EB2C0;
}
