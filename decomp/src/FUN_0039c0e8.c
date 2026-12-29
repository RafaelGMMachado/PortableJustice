#include "../include/function_names.h"
extern char D_003C5AC0[];
extern void GuardianAttackState_MeleeAttack_v1(char *, int);
extern void FUN_0017c7e8(char *);

extern void GuardianAttackState_HomingAttack_v1(void *, int);
extern void GuardianAttackState_LauncherAttack_v1(void *, int);
extern void GuardianAttackState_GatlinAttack_v1(void *, int);
void GuardianAttackState_destroy(char *self, int flags)
{
    *(char **)((char *)self + 0x4) = D_003C5AC0;
    GuardianAttackState_HomingAttack_v1((void *)((char *)self + 0xF8), 2);
    GuardianAttackState_LauncherAttack_v1((void *)((char *)self + 0xE4), 2);
    GuardianAttackState_GatlinAttack_v1((void *)((char *)self + 0xD0), 2);
    GuardianAttackState_MeleeAttack_v1((void *)((char *)self + 0xA8), 2);
    GuardianAttackState_MeleeAttack_v1(self + 0x80, 2);
    GuardianAttackState_MeleeAttack_v1(self + 0x58, 2);
    GuardianAttackState_MeleeAttack_v1(self + 0x30, 2);
    GuardianAttackState_MeleeAttack_v1(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
