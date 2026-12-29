#include "../include/function_names.h"
extern void WMLeaderStateAttack_Attack_destroy(char *, int);

void WMLeaderStateAttack_TailFlickAttack_v1(char *self, int flags)
{
    WMLeaderStateAttack_Attack_destroy(self, flags);
}
