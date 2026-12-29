#include "../include/function_names.h"
extern char D_006EBC20[];
extern char D_003E0160[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellGothamGirl_type(void)
{
    if (*(int *)D_006EBC20 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBC20, D_003E0160, &D_003FC1B8);
    }
    return D_006EBC20;
}
