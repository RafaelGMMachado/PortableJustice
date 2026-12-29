#include "../include/function_names.h"
extern char D_006EB6B0[];
extern char D_003DC800[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellPowerKick_type(void)
{
    if (*(int *)D_006EB6B0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB6B0, D_003DC800, &D_003FC1B8);
    }
    return D_006EB6B0;
}
