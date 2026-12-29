#include "../include/function_names.h"
extern char D_006EBA60[];
extern char D_003DEE18[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellExplodingBowShot_type(void)
{
    if (*(int *)D_006EBA60 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBA60, D_003DEE18, &D_003FC1B8);
    }
    return D_006EBA60;
}
