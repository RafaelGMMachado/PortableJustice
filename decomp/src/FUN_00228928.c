#include "../include/function_names.h"
extern char D_003BA670[];
extern void Spell_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void Power_StateManager_destroy(char *, int);

void SpellSpeedBoost_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA670;
    Power_StateManager_destroy(self + 0x30, 2);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
