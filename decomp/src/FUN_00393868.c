#include "../include/function_names.h"
extern char D_006EBD00[];
extern char D_003E0F48[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSGFlyingStrike_type(void)
{
    if (*(int *)D_006EBD00 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBD00, D_003E0F48, &D_003FC1B8);
    }
    return D_006EBD00;
}
