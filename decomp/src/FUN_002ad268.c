#include "../include/function_names.h"
extern void Breakable_v30(void *, void *);
struct A { char pad[0x118]; int w118; };
struct B { char pad[0x10]; int w10; };
void BreakableBarrel_v30(struct A *a, struct B *b) { if (a->w118) { b->w10 = 0x10000000; Breakable_v30(a, b); } }
