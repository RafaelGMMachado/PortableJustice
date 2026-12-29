#include "../include/function_names.h"
struct P { char pad[0xc]; int wc; };
struct O { char pad[4]; struct P *p; int w8; };
int StandardMaster_v7(struct O *o)
{
    int r = 0;
    int t = 0;
    if (o->p) t = o->p->wc != 0;
    if (t) r = o->w8 != 0;
    return r;
}
