#include "../include/function_names.h"
extern char D_006EBD40[];
extern char D_003E1368[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSGSuperPunch_type(void)
{
    if (*(int *)D_006EBD40 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBD40, D_003E1368, &D_003FC1B8);
    }
    return D_006EBD40;
}
