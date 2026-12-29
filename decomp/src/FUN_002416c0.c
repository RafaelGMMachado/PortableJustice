/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003BB598[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);
extern void FUN_00196ee8(void *, int);

void SpellBirdOfPrey_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BB598;
    list_free_all(self + 0xC4);
    FUN_00196ee8(self + 0x34, 2);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
