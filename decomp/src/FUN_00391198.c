#include "../include/function_names.h"
extern char D_006EB860[];
extern char D_003DD908[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellProtect_type(void)
{
    if (*(int *)D_006EB860 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB860, D_003DD908, &D_003FC1B8);
    }
    return D_006EB860;
}
