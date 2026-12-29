#include "../include/function_names.h"
extern char D_003C5D08[];
extern void ScriptActor_destroy(char *, int);
extern void FUN_0017b3b0(char *);
extern void StandardSlave_destroy(char *, int);

extern void FUN_001a5b18(void *, int);
void boss_WMLeaderCritter_destroy(char *self, int flags)
{
    *(char **)(self + 0) = D_003C5D08;
    FUN_001a5b18((void *)((char *)self + 0x4E8), 2);
    FUN_001a5b18((void *)((char *)self + 0x4A4), 2);
    StandardSlave_destroy(self + 0x488, 2);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
