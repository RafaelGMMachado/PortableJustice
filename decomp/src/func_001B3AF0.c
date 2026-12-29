#include "../include/function_names.h"
struct P { char p[0x80]; int v; };
struct O { char p[0x58]; struct P *q; };

void TriggerParams_v34(struct O *o, int x)
{
    struct P *q = o->q;
    if (q) {
        if (x)
            q->v = 0;
        else
            q->v = -1;
    }
}
