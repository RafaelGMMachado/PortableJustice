#include "../include/function_names.h"
extern void StandardTarget_v5(char *, int);
struct S { char pad0[1280]; int a; };
void FUN_002fb410(struct S *o, int v) { StandardTarget_v5((char *)o + 0x4B8, 0); o->a = v; }
