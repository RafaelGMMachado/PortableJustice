#include "../include/function_names.h"
extern char D_006EC830[];
extern char D_003E9A10[];
extern char D_003FC250;
void TheKeyState_type(void);
void __si_type_info_construct(void *, char *, void *);

void *TheKeyStateAttack_type(void)
{
    if (*(int *)D_006EC830 == 0) {
        TheKeyState_type();
        __si_type_info_construct(D_006EC830, D_003E9A10, &D_003FC250);
    }
    return D_006EC830;
}
