#include "../include/function_names.h"
extern char D_003C6DD0[];
extern void SimpleBehavior_destroy(char *, int);
extern void list_free_all(char *);
extern void Breakable_destroy(char *, int);
extern void FUN_0017b3b0(char *);

void boss_DoomsdayCloner_destroy(char *self, int flags)
{
    *(char **)self = D_003C6DD0;
    SimpleBehavior_destroy(self + 0x214, 2);
    list_free_all(self + 0x15C);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
