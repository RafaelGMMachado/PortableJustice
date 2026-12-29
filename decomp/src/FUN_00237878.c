#include "../include/function_names.h"
extern char D_003BAFA8[];
extern void Spell_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_0038d260(char *, int);

void SpellRainingArrows_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BAFA8;
    FUN_0038d260(self + 0x40, 2);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
