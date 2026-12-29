#include "../include/function_names.h"
extern char D_006EBA20[];
extern char D_003DE9F8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSledgeHammer_type(void)
{
    if (*(int *)D_006EBA20 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBA20, D_003DE9F8, &D_003FC1B8);
    }
    return D_006EBA20;
}
