#include "../include/function_names.h"
extern char D_006EBBE0[];
extern char D_003DFED0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellBirdOfPrey_type(void)
{
    if (*(int *)D_006EBBE0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBBE0, D_003DFED0, &D_003FC1B8);
    }
    return D_006EBBE0;
}
