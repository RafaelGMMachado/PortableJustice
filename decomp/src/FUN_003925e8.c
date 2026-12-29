#include "../include/function_names.h"
extern char D_006EBAE0[];
extern char D_003DF598[];
extern char D_003FC1B8;
void Spell_type(void);
void __si_type_info_construct(void *, char *, void *);

void *SpellGeyser_type(void)
{
    if (*(int *)D_006EBAE0 == 0) {
        Spell_type();
        __si_type_info_construct(D_006EBAE0, D_003DF598, &D_003FC1B8);
    }
    return D_006EBAE0;
}
