#include "../include/function_names.h"
extern char D_006EBCE0[];
extern char D_003E09D8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSGColdBreath_type(void)
{
    if (*(int *)D_006EBCE0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBCE0, D_003E09D8, &D_003FC1B8);
    }
    return D_006EBCE0;
}
