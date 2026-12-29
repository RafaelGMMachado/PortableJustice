#include "../include/function_names.h"
extern char D_006EC840[];
extern char D_003E9AA8[];
extern char D_003FC250;
void TheKeyState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *TheKeyStateTeleport_type(void)
{
    if (*(int *)D_006EC840 == 0) {
        TheKeyState_type();
        __si_type_info_construct(D_006EC840, D_003E9AA8, &D_003FC250);
    }
    return D_006EC840;
}
