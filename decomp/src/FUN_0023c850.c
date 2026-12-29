/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003BB208[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void SpellWaterbolt_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BB208;
    list_free_all(self + 0x3C);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
