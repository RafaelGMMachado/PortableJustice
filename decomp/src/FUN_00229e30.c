/* g++ 2.95 deleting destructor shape (hypothesis). */
#include "../include/function_names.h"
extern char D_003BA7A0[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void SpellSupersonicEvade_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA7A0;
    list_free_all(self + 0x38);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
