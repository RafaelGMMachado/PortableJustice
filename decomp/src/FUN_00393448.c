#include "../include/function_names.h"
extern char D_006EBC80[];
extern char D_003E04C8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellBCPowerKick_type(void)
{
    if (*(int *)D_006EBC80 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBC80, D_003E04C8, &D_003FC1B8);
    }
    return D_006EBC80;
}
