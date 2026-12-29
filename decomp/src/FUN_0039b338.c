#include "../include/function_names.h"
extern char D_006EC770[];
extern char D_003E91B8[];
extern char D_003FC250;
void TheKeyState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *TheKeyStateDeath_type(void)
{
    if (*(int *)D_006EC770 == 0) {
        TheKeyState_type();
        __si_type_info_construct(D_006EC770, D_003E91B8, &D_003FC250);
    }
    return D_006EC770;
}
