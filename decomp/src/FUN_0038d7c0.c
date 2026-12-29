#include "../include/function_names.h"
extern char D_006EB220[];
extern char D_003D80A0[];
extern char D_003FC140;
void PlayerState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *PlayerStateFalling_type(void)
{
    if (*(int *)D_006EB220 == 0) {
        PlayerState_type();
        __si_type_info_construct(D_006EB220, D_003D80A0, &D_003FC140);
    }
    return D_006EB220;
}
