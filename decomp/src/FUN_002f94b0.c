#include "../include/function_names.h"
extern int lib_strcmp(int, char *);
extern char D_003F9C48[];
struct S { char pad0[180]; int a; };
struct T { char pad[0x2C]; int f; };
int boss_Bee_v25(struct S *o, struct T *t) { if (o->a) return 1; return lib_strcmp(t->f, D_003F9C48) == 0; }
