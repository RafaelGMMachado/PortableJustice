#include "../include/function_names.h"
extern void list_free_all(void *);
extern void FUN_0017c7e8(void *);
extern char D_003C5BC0[];
void GuardianAttackState_LauncherAttack_v1(char *self, int flags)
{
    *(char **)(self + 8) = D_003C5BC0;
    list_free_all(self + 4);
    if (flags & 1)
        FUN_0017c7e8(self);
}
