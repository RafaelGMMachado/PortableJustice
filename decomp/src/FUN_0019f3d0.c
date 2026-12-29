#include "../include/function_names.h"
extern char D_003B71C0[];
extern void Spell_v6(void *);
extern void list_free_all(void *);
extern void FUN_0017b3b0(void *);

void Spell_destroy(char *self, int flags)
{
    *(char **)(self + 0x2C) = D_003B71C0;
    Spell_v6(self);
    list_free_all(self);
    if (flags & 1)
        FUN_0017b3b0(self);
}
