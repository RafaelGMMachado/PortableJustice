#include "../include/function_names.h"
extern char D_006EB520[];
extern char D_003DB6F8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellStanceOfSteel_type(void)
{
    if (*(int *)D_006EB520 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB520, D_003DB6F8, &D_003FC1B8);
    }
    return D_006EB520;
}
