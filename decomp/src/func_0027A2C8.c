#include "../include/function_names.h"
struct L { void *p; float f; int a; int b; int c; short s; short pad; int d; };
extern void FUN_00258758(void *, struct L *);

void BasicPickupActor_v23(void *a0)
{
    struct L l;
    int *q;
    l.p = a0;
    l.f = 1.0f;
    l.a = 0;
    q = &l.a;
    q[1] = 0;
    q[2] = 0;
    l.s = 0;
    l.d = 0;
    FUN_00258758(a0, &l);
}
