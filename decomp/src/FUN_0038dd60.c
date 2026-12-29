#include "../include/function_names.h"
extern char D_006EB2F0[];
extern char D_003D87C8[];
extern char D_003FC140;
void PlayerState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *PlayerStateNormal_type(void)
{
    if (*(int *)D_006EB2F0 == 0) {
        PlayerState_type();
        __si_type_info_construct(D_006EB2F0, D_003D87C8, &D_003FC140);
    }
    return D_006EB2F0;
}
