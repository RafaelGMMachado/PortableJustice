#include "../include/function_names.h"
extern char D_006EB4E0[];
extern char D_003DB338[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellFlyingStrike_type(void)
{
    if (*(int *)D_006EB4E0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB4E0, D_003DB338, &D_003FC1B8);
    }
    return D_006EB4E0;
}
