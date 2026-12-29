#include "../include/function_names.h"
extern char D_006EC630[];
extern char D_003E65C0[];
extern char D_003FC170;
void IEffects_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardEffects_type(void)
{
    if (*(int *)D_006EC630 == 0) {
        IEffects_type();
        __si_type_info_construct(D_006EC630, D_003E65C0, &D_003FC170);
    }
    return D_006EC630;
}
