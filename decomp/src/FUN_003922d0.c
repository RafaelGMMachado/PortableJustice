#include "../include/function_names.h"
extern char D_006EBA80[];
extern char D_003DF038[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellFireBowShot_type(void)
{
    if (*(int *)D_006EBA80 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBA80, D_003DF038, &D_003FC1B8);
    }
    return D_006EBA80;
}
