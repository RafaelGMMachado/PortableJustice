#include "../include/function_names.h"
extern void FUN_001a4038(int);
struct S { char pad0[108]; int a; };
void TheKeyStateAttack_StreamAttack_v3(struct S *o) { FUN_001a4038(o->a); o->a = -1; }
