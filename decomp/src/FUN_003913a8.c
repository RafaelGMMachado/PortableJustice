#include "../include/function_names.h"
extern char D_006EB8A0[];
extern char D_003DDAC0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellFlurryoffists_type(void)
{
    if (*(int *)D_006EB8A0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB8A0, D_003DDAC0, &D_003FC1B8);
    }
    return D_006EB8A0;
}
