#include "../include/function_names.h"
extern char D_003C5750[];
extern void TheKeyStateAttack_SpinAttack_v1(char *, int);
extern void TheKeyStateAttack_CheapshotAttack_v1(char *, int);
extern void TheKeyStateAttack_StreamAttack_v1(char *, int);
extern void TheKeyStateAttack_RapidFireAttack_v1(char *, int);
extern void TheKeyStateAttack_ClawAttack_v1(char *, int);
extern void FUN_0017c7e8(char *);

void TheKeyStateAttack_destroy(char *self, int flags)
{
    *(char **)((char *)self + 0x4) = D_003C5750;
    TheKeyStateAttack_SpinAttack_v1((void *)((char *)self + 0xC8), 2);
    TheKeyStateAttack_ClawAttack_v1(self + 0xB0, 2);
    TheKeyStateAttack_RapidFireAttack_v1(self + 0x90, 2);
    TheKeyStateAttack_StreamAttack_v1(self + 0x20, 2);
    TheKeyStateAttack_CheapshotAttack_v1(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
