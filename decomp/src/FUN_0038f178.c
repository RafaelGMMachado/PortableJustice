#include "../include/function_names.h"
extern char D_006EB540[];
extern char D_003DB898[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSuperPunch_type(void)
{
    if (*(int *)D_006EB540 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB540, D_003DB898, &D_003FC1B8);
    }
    return D_006EB540;
}
