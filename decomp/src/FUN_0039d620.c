#include "../include/function_names.h"
extern char D_003C65E8[];
extern void WMLeaderStateAttack_TailSpinAttack_v1(char *, int);
extern void WMLeaderStateAttack_EyeBeamAttack_v1(char *, int);
extern void WMLeaderStateAttack_TailFlickAttack_v1(char *, int);
extern void WMLeaderStateAttack_TailWhipAttack_v1(char *, int);
extern void FUN_0017c7e8(char *);

extern void WMLeaderStateAttack_LeapAttack_v1(void *, int);
extern void WMLeaderStateAttack_SlashAttack_v1(void *, int);
void WMLeaderStateAttack_destroy(char *self, int flags)
{
    *(char **)((char *)self + 0x4) = D_003C65E8;
    WMLeaderStateAttack_LeapAttack_v1((void *)((char *)self + 0x84), 2);
    WMLeaderStateAttack_SlashAttack_v1((void *)((char *)self + 0x6C), 2);
    WMLeaderStateAttack_TailWhipAttack_v1(self + 0x54, 2);
    WMLeaderStateAttack_TailSpinAttack_v1(self + 0x3C, 2);
    WMLeaderStateAttack_TailFlickAttack_v1(self + 0x24, 2);
    WMLeaderStateAttack_EyeBeamAttack_v1(self + 8, 2);
    if (flags & 1)
        FUN_0017c7e8(self);
}
