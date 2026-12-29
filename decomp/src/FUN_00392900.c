#include "../include/function_names.h"
extern char D_006EBB40[];
extern char D_003DF8F8[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellWhirlpool_type(void)
{
    if (*(int *)D_006EBB40 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBB40, D_003DF8F8, &D_003FC1B8);
    }
    return D_006EBB40;
}
