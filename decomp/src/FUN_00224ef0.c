#include "../include/function_names.h"
asm(".extern D_003F8D10, 4");
/* g++ 2.95 deleting destructor shape (hypothesis). */
extern char D_003BA410[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

extern int D_003F8D10;
void SpellProtect_destroy(char *self, int flags)
{
    *(char **)(self + 44) = D_003BA410;
    D_003F8D10 = 0;
    list_free_all(self + 0x4C);
    list_free_all((void *)((char *)self + 0x30));
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
