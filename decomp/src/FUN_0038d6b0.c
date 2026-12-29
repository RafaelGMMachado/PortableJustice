#include "../include/function_names.h"
extern char D_006EB1F0[];
extern char D_003D7D98[];
extern char D_003FC140;
void PlayerState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *PlayerStateBlocking_type(void)
{
    if (*(int *)D_006EB1F0 == 0) {
        PlayerState_type();
        __si_type_info_construct(D_006EB1F0, D_003D7D98, &D_003FC140);
    }
    return D_006EB1F0;
}
