#include "../include/function_names.h"
extern char D_003B9048[];
extern char D_003DAF30[];
extern int D_003F736C;
extern void debug_print(int, char *, int);
extern void list_free_all(char *);
extern void Spell_destroy(char *, int);
extern void FUN_0017b3b0(char *);

void SpellFlyingStrike_destroy(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003B9048;
    debug_print(0x800000, D_003DAF30, D_003F736C);
    list_free_all(self + 0x6C);
    list_free_all(self + 0x34);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
