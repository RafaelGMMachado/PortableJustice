#include "../include/function_names.h"
extern void TheKeyStateAttack_Attack_destroy(char *, int);

void TheKeyStateAttack_RapidFireAttack_v1(char *self, int flags)
{
    TheKeyStateAttack_Attack_destroy(self, flags);
}
