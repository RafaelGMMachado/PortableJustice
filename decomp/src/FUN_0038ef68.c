#include "../include/function_names.h"
extern char D_006EB500[];
extern char D_003DB5E0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellHeatVision_type(void)
{
    if (*(int *)D_006EB500 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB500, D_003DB5E0, &D_003FC1B8);
    }
    return D_006EB500;
}
