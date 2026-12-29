#include "../include/function_names.h"
extern char D_006EBC00[];
extern char D_003E0048[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellBullseye_type(void)
{
    if (*(int *)D_006EBC00 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBC00, D_003E0048, &D_003FC1B8);
    }
    return D_006EBC00;
}
