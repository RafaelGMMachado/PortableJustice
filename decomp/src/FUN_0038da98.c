#include "../include/function_names.h"
extern char D_006EB290[];
extern char D_003D8480[];
extern char D_003FC140;
void PlayerState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *PlayerStateKnockBack_type(void)
{
    if (*(int *)D_006EB290 == 0) {
        PlayerState_type();
        __si_type_info_construct(D_006EB290, D_003D8480, &D_003FC140);
    }
    return D_006EB290;
}
