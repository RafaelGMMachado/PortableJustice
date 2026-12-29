#include "../include/function_names.h"
extern char D_006EBBA0[];
extern char D_003DFC10[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellThanaStrike_type(void)
{
    if (*(int *)D_006EBBA0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBBA0, D_003DFC10, &D_003FC1B8);
    }
    return D_006EBBA0;
}
