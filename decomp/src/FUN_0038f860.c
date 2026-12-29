#include "../include/function_names.h"
extern char D_006EB5F0[];
extern char D_003DBF88[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellLeapingFuryKick_type(void)
{
    if (*(int *)D_006EB5F0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB5F0, D_003DBF88, &D_003FC1B8);
    }
    return D_006EB5F0;
}
