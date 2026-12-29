#include "../include/function_names.h"
extern char D_006EB560[];
extern char D_003DB9D0[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellBatarang_type(void)
{
    if (*(int *)D_006EB560 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB560, D_003DB9D0, &D_003FC1B8);
    }
    return D_006EB560;
}
