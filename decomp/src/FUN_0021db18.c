#include "../include/function_names.h"
extern char D_003B9F10[];
extern void Spell_destroy(char *, int);
extern void FUN_0017b3b0(char *);

void SpellPsychicPulse_destroy(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003B9F10;
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
