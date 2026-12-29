#include "../include/function_names.h"
extern char D_003C6980[];
extern void ScriptActor_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void FUN_003112e8(char *, int);

void boss_Doomsday_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C6980;
    FUN_003112e8(self + 0x4E0, 2);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
