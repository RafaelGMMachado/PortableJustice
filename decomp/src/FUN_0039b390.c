#include "../include/function_names.h"
extern char D_006EC780[];
extern char D_003E9228[];
extern char D_003FC250;
void TheKeyState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *TheKeyStateEvade_type(void)
{
    if (*(int *)D_006EC780 == 0) {
        TheKeyState_type();
        __si_type_info_construct(D_006EC780, D_003E9228, &D_003FC250);
    }
    return D_006EC780;
}
