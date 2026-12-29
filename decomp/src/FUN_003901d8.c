#include "../include/function_names.h"
extern char D_006EB6D0[];
extern char D_003DCB18[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellThrowTiara_type(void)
{
    if (*(int *)D_006EB6D0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB6D0, D_003DCB18, &D_003FC1B8);
    }
    return D_006EB6D0;
}
