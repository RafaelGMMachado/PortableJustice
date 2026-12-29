#include "../include/function_names.h"
extern char D_006EB650[];
extern char D_003DC3C0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellLassoCapture_type(void)
{
    if (*(int *)D_006EB650 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB650, D_003DC3C0, &D_003FC1B8);
    }
    return D_006EB650;
}
