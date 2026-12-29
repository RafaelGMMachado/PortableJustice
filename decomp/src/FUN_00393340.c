#include "../include/function_names.h"
extern char D_006EBC60[];
extern char D_003E03D8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellBCMartial_type(void)
{
    if (*(int *)D_006EBC60 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBC60, D_003E03D8, &D_003FC1B8);
    }
    return D_006EBC60;
}
