#include "../include/function_names.h"
extern char D_003C2CA0[];
extern void StandardEffects_destroy(void *, int);
extern void StandardModel_destroy(void *, int);
extern void StandardScripting_destroy(void *, int);
extern void StandardExternalForce_destroy(void *, int);
extern void StandardMaster_destroy(void *, int);
extern void StandardSlave_destroy(void *, int);
extern void StandardBehavior_destroy(void *, int);
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);

void ScriptActor_destroy(char *self, int flags)
{
    *(char **)self = D_003C2CA0;
    StandardEffects_destroy(self + 0x478, 2);
    StandardModel_destroy(self + 0x448, 2);
    StandardScripting_destroy(self + 0x3E8, 2);
    StandardExternalForce_destroy(self + 0x3D0, 2);
    StandardMaster_destroy(self + 0x348, 2);
    StandardSlave_destroy(self + 0x334, 2);
    StandardBehavior_destroy(self + 0x58, 2);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
