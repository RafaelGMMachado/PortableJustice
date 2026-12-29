#include "../include/function_names.h"
extern char D_006EBB60[];
extern char D_003DFA20[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellMaceThrow_type(void)
{
    if (*(int *)D_006EBB60 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBB60, D_003DFA20, &D_003FC1B8);
    }
    return D_006EBB60;
}
