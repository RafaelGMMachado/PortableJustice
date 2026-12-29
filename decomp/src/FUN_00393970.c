#include "../include/function_names.h"
extern char D_006EBD20[];
extern char D_003E1200[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSGHeatVision_type(void)
{
    if (*(int *)D_006EBD20 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBD20, D_003E1200, &D_003FC1B8);
    }
    return D_006EBD20;
}
