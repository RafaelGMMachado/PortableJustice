#include "../include/function_names.h"
extern char D_006EBAC0[];
extern char D_003DF488[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellShockBowShot_type(void)
{
    if (*(int *)D_006EBAC0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBAC0, D_003DF488, &D_003FC1B8);
    }
    return D_006EBAC0;
}
