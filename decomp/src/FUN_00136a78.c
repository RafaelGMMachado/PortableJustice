/* Hypothesis: restarts the effect handle when it is no longer alive. */
#include "../include/function_names.h"
extern int FUN_0018e238(int);
extern int FUN_0018de00(int, int, float, int, int, int, int, int);
extern void FUN_00136b58(char *);

void EffectProjectileSwoosh_v1(char *self)
{
    if (!FUN_0018e238(*(int *)(self + 0x10))) {
        *(int *)(self + 0x10) = FUN_0018de00(*(int *)(self + 0x24), *(int *)(self + 0x28),
            *(float *)(self + 0x2C), 2, *(int *)(self + 0x34), *(int *)(self + 0x38),
            *(int *)(self + 0x3C), *(int *)(self + 0x40));
        FUN_00136b58(self);
        FUN_00136b58(self);
    }
    FUN_00136b58(self);
}
