#include "../include/function_names.h"
extern char D_006EB920[];
extern char D_003DE028[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellSupersonicEvade_type(void)
{
    if (*(int *)D_006EB920 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB920, D_003DE028, &D_003FC1B8);
    }
    return D_006EB920;
}
