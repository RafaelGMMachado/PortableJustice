#include "../include/function_names.h"
extern char D_003C41C0[];
void FUN_0017c7e8(void *);
void FUN_001a5b18(void *, int);
void ScriptActor_destroy(void *, int);
void FUN_0017b3b0(void *);

void boss_Darkseid_destroy(char *self, int flags) {
    *(char **)self = D_003C41C0;
    FUN_0017c7e8(*(void **)(self + 0x50C));
    FUN_001a5b18(self + 0x9E4, 2);
    FUN_001a5b18(self + 0x9A0, 2);
    ScriptActor_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
