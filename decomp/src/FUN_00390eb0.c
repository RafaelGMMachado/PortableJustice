#include "../include/function_names.h"
extern char D_006EB820[];
extern char D_003DD680[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellMirrorImage_type(void)
{
    if (*(int *)D_006EB820 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EB820, D_003DD680, &D_003FC1B8);
    }
    return D_006EB820;
}
