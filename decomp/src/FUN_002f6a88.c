#include "../include/function_names.h"
extern char D_003C5040[];
extern int D_003F7DC8;
asm(".extern D_003F7DC8, 4");
void FUN_0017b3b0(void *);
void FUN_001a5b18(void *, int);
void ScriptActor_destroy(void *, int);

void boss_QueenBee_destroy(char *self, int flags) {
    *(char **)self = D_003C5040;
    D_003F7DC8 = 0;
    FUN_001a5b18(self + 0x59C, 2);
    FUN_001a5b18(self + 0x558, 2);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
