#include "../include/function_names.h"
extern char D_006EBBC0[];
extern char D_003DFD68[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellWarcry_type(void)
{
    if (*(int *)D_006EBBC0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBBC0, D_003DFD68, &D_003FC1B8);
    }
    return D_006EBBC0;
}
