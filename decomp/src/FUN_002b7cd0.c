#include "../include/function_names.h"
struct VEnt { short delta; short index; void (*fn)(); };
struct O { struct VEnt *vt; char pad[8]; int wc; };
void StandardSlave_v2(struct O *o, int *a)
{
    if (o->wc) {
        o->wc = 0;
        o->vt[5].fn((char *)o + o->vt[5].delta, *a, 0);
    }
}
