#include "../include/function_names.h"
extern char D_006EC7C0[];
extern char D_003E9540[];
extern char D_003FC250;
void TheKeyState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *TheKeyStateMove_type(void)
{
    if (*(int *)D_006EC7C0 == 0) {
        TheKeyState_type();
        __si_type_info_construct(D_006EC7C0, D_003E9540, &D_003FC250);
    }
    return D_006EC7C0;
}
