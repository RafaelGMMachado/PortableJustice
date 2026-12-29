#include "../include/function_names.h"
extern char D_003B9178[];
extern void Spell_destroy(char *, int);
extern void FUN_0017b3b0(char *);

void SpellStanceOfSteel_destroy(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003B9178;
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
