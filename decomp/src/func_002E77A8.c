#include "../include/function_names.h"
struct C { char pad[0xC]; int f; }; struct S { char pad0[0x504]; struct C *p; };
int boss_GorillaGrodd_v25(struct S *o, int a) { int r = 0; struct C *c = o->p; if (c == 0) { if (a == 0) goto yes; goto end; } if (c->f != a) goto end; yes: r = 1; end: return r; }
