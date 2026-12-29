#include "../include/function_names.h"
extern void FUN_001a4038(int);
struct S { char pad0[28]; int a; };
void TheKeyStateAttack_RapidFireAttack_v3(struct S *o) { FUN_001a4038(o->a); o->a = -1; }
