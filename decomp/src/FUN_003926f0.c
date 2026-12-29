#include "../include/function_names.h"
extern char D_006EBB00[];
extern char D_003DF6D8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSwordOfAtlantis_type(void)
{
    if (*(int *)D_006EBB00 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBB00, D_003DF6D8, &D_003FC1B8);
    }
    return D_006EBB00;
}
