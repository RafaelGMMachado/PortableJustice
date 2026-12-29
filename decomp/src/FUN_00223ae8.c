#include "../include/function_names.h"
extern char D_003BA378[];
extern void Spell_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_001730e0(char *, int);

void SpellPolymorph_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA378;
    FUN_001730e0(self + 0x3C, 2);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
