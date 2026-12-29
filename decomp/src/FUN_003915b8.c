#include "../include/function_names.h"
extern char D_006EB8E0[];
extern char D_003DDD80[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSpeedBoost_type(void)
{
    if (*(int *)D_006EB8E0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB8E0, D_003DDD80, &D_003FC1B8);
    }
    return D_006EB8E0;
}
