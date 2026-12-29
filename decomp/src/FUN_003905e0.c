#include "../include/function_names.h"
extern char D_006EB730[];
extern char D_003DCDC0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellMindControl_type(void)
{
    if (*(int *)D_006EB730 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB730, D_003DCDC0, &D_003FC1B8);
    }
    return D_006EB730;
}
