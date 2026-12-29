#include "../include/function_names.h"
extern char D_006EBCA0[];
extern char D_003E06A0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellBCScream_type(void)
{
    if (*(int *)D_006EBCA0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBCA0, D_003E06A0, &D_003FC1B8);
    }
    return D_006EBCA0;
}
