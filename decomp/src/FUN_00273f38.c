#include "../include/function_names.h"
extern char D_003BD5F8[];
extern void CreatureAnimation_destroy(char *, int);
extern void FUN_0017c7e8(char *);

extern void StandardSteering_destroy(void *, int);
void CreatureBehavior_destroy(char *self, int flags)
{
    *(char **)self = D_003BD5F8;
    StandardSteering_destroy((void *)((char *)self + 0x10), 2);
    CreatureAnimation_destroy(self + 4, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
